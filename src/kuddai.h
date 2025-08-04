#pragma once

#include <deque>
#include "common.h"
#include "core2duo.h"

namespace kuddai {

int Sample(int total) {
  static constexpr int kSeed = 42;
  static mt19937 generator(kSeed);
  uniform_int_distribution<int> distribution(0, total - 1);
  return distribution(generator);
}

struct Entry {
  const int pid;
  int tid;
  int tpid;
};

pair<Solution, unordered_set<int>> GreedySolve(const Inputs &inputs, vector<Entry>& entries) {
  Solution solution;
  solution.score = 0;
  unordered_set<int> used;

  auto pizzas = inputs.pizzas;
  sort(pizzas.begin(), pizzas.end(), [](Pizza& a, Pizza& b) -> bool{
    return a.ing.size() > b.ing.size();
  });

  for (int team_size = 4; team_size >= 2; --team_size) {
    int input;
    if (team_size == 4) input = inputs.T4;
    if (team_size == 3) input = inputs.T3;
    if (team_size == 2) input = inputs.T2;
    cout << team_size << endl;
    forn(i, input) {
      unordered_set<int> used_ing;
      unordered_set<int> used_pizzas;
      vector<Pizza> local;
      forn(j, team_size) {
        Pizza best_p = Pizza();
        int best = -1;
        for (const auto& p : pizzas) {
          if (used.count(p.id) != 0 || used_pizzas.count(p.id) != 0) {
            continue;
          }
          int free_ing = 0;
          for (auto ing : p.ing) {
            if (used_ing.count(ing) == 0) {
              free_ing++;
            }
          }
          if (free_ing > best) {
            best = free_ing;
            best_p = p;
            break;
          }
        }
        if (best == -1) {
          // Not found
          break;
        }
        local.push_back(best_p);
        used_pizzas.insert(best_p.id);
        for (auto ing: best_p.ing) {
          used_ing.insert(ing);
        }
      }
      if (local.size() != team_size) {
        // Break'ed from for above
        break;
      }
      Team t;
      t.L = team_size;
      solution.score += used_ing.size() * used_ing.size();
      for (auto &p : local) {
        t.pizza_ids.push_back(p.id);
        entries.push_back({
          .pid = static_cast<int>(p.id),
          .tid = static_cast<int>(solution.teams.size()),
          .tpid = static_cast<int>(t.pizza_ids.size() - 1),
        });
        used.insert(p.id);
      }
      solution.teams.push_back(t);
    }
  }
  solution.D = solution.teams.size();
  return {solution, used};
}

struct Tabu {
  Tabu(int nb_vertices, int max_size)
    : max_size_(max_size),
      vertex_to_presense_(nb_vertices, false) {
    ASSERT(max_size_ >= 1, "must have at least 1 element");
  }

  bool Has(int v) const {
    return vertex_to_presense_[v];
  }

  void Push(int v) {
    ASSERT(!vertex_to_presense_[v], "mustn't be in tabu list");
    vertex_to_presense_[v] = true;
    queue_.push_back(v);
    while (queue_.size() > max_size_) {
      Pop();
    }
  }

  void Pop() {
    ASSERT(!queue_.empty(), "Mustn't be empty");
    int v = queue_.front();
    queue_.pop_front();
    vertex_to_presense_[v] = false;
  }

  int max_size_;
  vector<bool> vertex_to_presense_;
  deque<int> queue_;
};

int64_t Score(Solution& sol, const Entry& e, const Inputs& inputs) {
  if (e.tid == -1) {
    return 0;
  }

  auto& team = sol.teams[e.tid];

  unordered_set<int> used_ing;
  for (auto pid : team.pizza_ids) {
    for (auto in : inputs.pizzas[pid].ing) {
      used_ing.insert(in);
    }
  }
  return used_ing.size() * used_ing.size();
}

void Swap(Solution& s, Entry& e1, Entry& e2) {
  if (e1.tid != -1) {
    s.teams[e1.tid].pizza_ids[e1.tpid] = e2.pid;
  }
  if (e2.tid != -1) {
    s.teams[e2.tid].pizza_ids[e2.tpid] = e1.pid;
  }
  std::swap(e1.tid, e2.tid);
  std::swap(e1.tpid, e2.tpid);
}

string ReplaceExt(string s, const string &newExt) {
  string::size_type i = s.rfind('.', s.length());
  if (i != string::npos) {
    s.replace(i + 1, newExt.length(), newExt);
  }
  return s;
}

int64_t ReadScore(string filename) {
  ifstream fin(filename);
  if (!fin) {
    return -1;
  }

  int64_t score = -1;
  fin >> score;
  return score;
}

Solution Solve(Inputs inputs) { 
  vector<Entry> entries;

  Solution sol;
  bool success = ReadSolution(sol, ReplaceExt(inputs.filename, "out"));
  auto score = ReadScore(ReplaceExt(inputs.filename, "score"));
  ASSERT(success, "must be success");
  ASSERT(score != -1, "must be positive");
  sol.score = score;
  // sol.teams
  unordered_set<int> used;
  forn(tid, sol.teams.size()) {
    auto& team = sol.teams[tid];
    forn(tpid, team.pizza_ids.size()) {
      auto pid = team.pizza_ids[tpid];
      entries.push_back({
        .pid = pid,
        .tid = tid,
        .tpid = tpid,
      });
      used.insert(pid);
    }
  }

  //auto [sol, used] = GreedySolve(inputs, entries);
  for (auto& pizza : inputs.pizzas) {
    if (used.count(pizza.id) == 0) {
      entries.push_back({
        .pid = static_cast<int>(pizza.id),
        .tid = -1,
        .tpid = -1,
      });
    }
  }
  //unordered_set<int> entry_ids;
  //for (auto& e : entries) {
  //  auto [it, success] = entry_ids.insert(e.pid);
  //  ASSERT(success, "has non unique pid");
  //}

  // cout << "kuddai 349 " << entries[349].pid << endl;
  // cout << "kuddai 270 " << entries[270].pid << endl;
  //349 270
  cout << "entries " << entries.size() << ", pizzas " << inputs.pizzas.size() << endl;
  ASSERT(entries.size() == inputs.pizzas.size(), "size should match");
  size_t nb_pizzas = inputs.pizzas.size();
  cout << "initial score " << sol.score << endl;
  Tabu tabu(inputs.pizzas.size(), 100);
  size_t nb_iters = 1'000'000;
  size_t nb_fails = 0;
  forn(iter, nb_iters) {  
    nb_fails++;
    if (iter % 10'000 == 0) {
      cout << "i " << iter << " " << sol.score << endl;
    }
    //cout << "kuddai before 0" << endl;
    //cout << "kuddai 349 " << entries[349].pid << endl;
    //cout << "kuddai 270 " << entries[270].pid << endl;
    int e1_id = Sample(nb_pizzas);
    auto* e1 = &entries[e1_id];
    int j = 0;
    while (tabu.Has(e1->pid) && j < 50) {
      ++j;
      e1_id = Sample(nb_pizzas);
      e1 = &entries[e1_id];
      continue;
    }
    int e2_id = Sample(nb_pizzas);
    auto* e2 = &entries[e2_id];
    j = 0;
    while (tabu.Has(e2->pid) && j < 50 && e2_id == e1_id) {
      ++j;
      e2_id = Sample(nb_pizzas);
      e2 = &entries[e2_id];
      continue;
    }
    if (e1->tid == -1 && e2->tid == -1) {
      continue;
    }
    if (e2_id == e1_id) {
      continue;
    }
    // cout << "kuddai eids " << e2_id << " " << e1_id << endl;
    // cout << "kuddai pids " << e2->pid  << " " << e2->pid << endl;

    if (e1->pid == e2->pid) {
      ASSERT(e1->pid != e2->pid, "must be uniqe pids");
    }

    int64_t score_before = Score(sol, *e2, inputs) + Score(sol, *e1, inputs);
    Swap(sol, *e1, *e2); 
    int64_t score_after = Score(sol, *e2, inputs) + Score(sol, *e1, inputs);
    if (score_after > score_before) {
      if (!tabu.Has(e1->pid)) {
        tabu.Push(e1->pid);
      }
      if (!tabu.Has(e1->pid)) {
        tabu.Push(e2->pid);
      }
      sol.score += score_after - score_before;
      nb_fails = 0;
    } else {
      Swap(sol, *e1, *e2); 
      // cout << "kuddai iter didn't work " << iter << " score " << sol.score << endl;
    }
  }

  return sol;
}

}  // namespace kuddai
