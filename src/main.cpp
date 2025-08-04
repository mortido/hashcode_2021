// Common, Task definition, Inputs, Solution, Evaluate, ReadInputs
#include "common.h"
// Our solutions
#include "core2duo.h"
//#include "kmeaw.h"
//#include "kuddai.h"
#include "mortido.h"
#include "bot.h"
// Better stacktraces on the crash.
#include "stacktrace.h"
#include <tuple>
#include <iomanip>
#include <locale>

using namespace std;

using Solver = std::function<Solution(Solution, Inputs)>;

class comma_numpunct : public std::numpunct<char> {
protected:
    char do_thousands_sep() const override {
        return ',';
    }

    std::string do_grouping() const override {
        return "\03";
    }
};

template<class T>
std::string FormatScore(T value) {
    static std::locale comma_locale(std::locale(), new comma_numpunct());
    std::stringstream ss;
    ss.imbue(comma_locale);
    ss << std::fixed << value;
    return ss.str();
}

string ReplaceExt(string s, const string &new_ext) {
    string::size_type i = s.rfind('.', s.length());
    if (i != string::npos) {
        s.replace(i + 1, new_ext.length(), new_ext);
    }
    return s;
}

typedef std::chrono::high_resolution_clock Time;
typedef chrono::duration<float> sec;

int main(int argc, char *argv[]) {
    SetupStackTrace();

    unsigned seed = time(nullptr) ^getpid();
    cerr << "SEED: " << seed << endl << endl;

    srand(seed);
    if (argc == 1) {
        cerr << "Please provide file name to solve" << endl;
        return 1;
    }

    for (size_t input_i = 1; input_i < argc; input_i++) {
        string input_name = string(argv[input_i]);
        string ans_name = ReplaceExt(input_name, "out");

        cerr << "===============[ " << input_name << " ]===============" << endl;
        cerr << "READING INPUTS... ";
        Inputs inputs = ReadInputs(input_name);
        cerr << "OK" << endl;

        Solution best;
        long long initial_best_score;
        cerr << "READING PREV SOLUTION... ";
        if (ReadSolution(inputs, best, ans_name)) {
            cerr << "OK" << endl;
            cerr << "EVALUATING PREV SOLUTION... ";
            best.score = Evaluate(best, inputs);
            initial_best_score = best.score;
            if (best.score == 0) {
                best.score = -1;
            }
            cerr << "score: " << FormatScore(best.score) << endl;
        } else {
            cerr << "FAILED: doesn't exist" << endl;
            best.score = -1;
        }

        vector<tuple<string, Solver, int, int>> solvers = {
//            make_tuple("core2duo", core2duo::Solve, 1, 1),
//            make_tuple("kuddai", kuddai::Solve, 1, 1),
//            make_tuple("mortido", mortido::Solve, 1, 1),
                make_tuple("mortido", mortido::Solve_E, 1, 1),
                make_tuple("core2duo:local_search", core2duo::LocalSearch, 10000, 100),
        };

        cerr << endl << "SOLVING:" << endl;
        for (auto &[name, solver, repeats, verbose_freq] : solvers) {
            long long last_verbose_best_score = best.score;
            forn(i, repeats) {
                auto t0 = Time::now();
                Solution result = solver(best, inputs);
                auto t1 = Time::now();
                result.score = Evaluate(result, inputs);
                auto t2 = Time::now();

                auto time_sec_solve = chrono::duration_cast<sec>(t1 - t0).count();
                auto time_sec_eval = chrono::duration_cast<sec>(t2 - t1).count();
                if (result.score > best.score) {
                    best = result;
                    SaveSolution(inputs, best, ans_name);
                }

                if (i % verbose_freq == 0 || i == repeats - 1) {
                    cerr << name << " " << i + 1 << "/" << repeats;
                    cerr << " solve_t: " << time_sec_solve << "s";
                    cerr << " eval_t: " << time_sec_eval << "s";
                    cerr << " score: " << FormatScore(result.score);

                    if (best.score > last_verbose_best_score) {
                        long long diff = best.score - last_verbose_best_score;
                        last_verbose_best_score = best.score;
                        cerr << " BEST IMPROVED by " << FormatScore(diff);
//                        notify(best.score, diff, input_name, name);
                    }
                    cerr << endl;
                }
            }
            cerr << "----------" << endl;
        }
        cerr << endl << "TOTAL BEST SCORE: " << FormatScore(best.score);
        if (best.score > initial_best_score) {
            cerr << " (up by " << FormatScore(best.score - initial_best_score) << ")" << endl;
        } else {
            cerr << " (NOT IMPROVED)" << endl;
        }
    }
    return 0;
}
