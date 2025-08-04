#pragma once

#include "common.h"


namespace core2duo {

static unsigned int g_seed = 1337;
inline void fast_srand(unsigned int seed) {
  //Seed the generator
  g_seed = seed;
}
inline int fastrand() {
  //fastrand routine returns one integer, similar output value range as C lib.
  g_seed = (214013 * g_seed + 2531011);
  return (g_seed >> 16u) & 0x7FFF;
}
inline int fastRandInt(int maxSize) {
  return fastrand() % maxSize;
}
inline int fastRandInt(int a, int b) {
  return(a + fastRandInt(b - a));
}


struct Car {
  vector<int> streets {};
  int left {};
  int index {};
};

struct State {
  std::vector<Car>cars {};
  std::unordered_map<int, unordered_map<int, int>> inters {};

  void print(unordered_map<int, Street>& streets_by_id) {
    for (const auto& car : cars) {
      fprintf(stdout, "left %d, index %d, path:", car.left, car.index);
      for (const auto& id : car.streets) {
        fprintf(stdout, " %d (->%d)", id, streets_by_id[id].to);
      }
      fprintf(stdout, "\n");
    }

    for (const auto& [int_id, inter] : inters) {
      fprintf(stdout, "Int %d:\n", int_id);
      for (const auto& [street_id, n] : inter) {
        fprintf(stdout, "%d -> %d\n", street_id, n);
      }
    }
    fprintf(stdout, "\n\n");
  }
};

int gcd(std::vector<int> values) {
  assert(!values.empty());
  int result = values[0];
  for (int i = 0; i < values.size(); ++i) {
    result = std::gcd(result, values[i]);
    if (result == 1) {
      return result;
    }
  }
  return result;
}

State simulate(const Inputs& inp, const State& prev, unordered_map<int, unordered_map<int, int>>& q, int t,
               unordered_map<int, Street>& streets_by_id) {
  State next;
  next.inters = prev.inters;
  for (auto car : prev.cars) {
    int intersection_id = streets_by_id[car.streets[car.index]].to;
    if (car.left == 0) {
      int sum = 0;
      int curr = 0;
      for (const auto& [street_id, n]: q[intersection_id]) {
        if (street_id == car.streets[car.index]) {
          curr = n;
        }
        sum += n;
      }
      assert(curr > 0);
      assert(sum > 0);

      float chance = sum > 0 ? static_cast<float>(curr) / sum : 0.0f;
      float x = (float)rand()/(float)(RAND_MAX);
      //cout << "sum " <<  sum << " curr " << curr << " chance " << chance << " x " << x <<endl;

      if (x >= chance) {
        // Ne povezlo
        next.cars.push_back(car);
        continue;
      }
      next.inters[intersection_id][car.streets[car.index]]--;
      ++car.index;
      if (car.index >= car.streets.size()) {
        // Car disappeared
        continue;
      }
      car.left = streets_by_id[car.streets[car.index]].length;
    } else {
      --car.left;
      if (car.left == 0) {
        ++next.inters[intersection_id][car.streets[car.index]];
      }
    }
    next.cars.push_back(car);
  }

  return next;
}

Solution Solve(const Inputs &inputs) {
  std::vector<State> sim;
  sim.resize(inputs.D);

  unordered_map<int, Street> streets_by_id;
  for (const auto& s : inputs.streets) {
    streets_by_id[s.id] = s;
  }

  unordered_map<int, unordered_map<int, int>> s;

  State initial{};
  for (const auto& path : inputs.paths) {
    Car car;
    car.streets = path;
    int street_id = path[0];
    car.left = 0;
    car.index = 0;
    initial.cars.push_back(car);
    initial.inters[streets_by_id[street_id].to][street_id]++;
  }
  s = initial.inters;

  sim[0] = initial;
  initial.print(streets_by_id);

  cout << "INP" << inputs.D << endl;

  for (int _i = 1; _i < inputs.D; ++_i) {
    if (_i % 100 == 0) {
      cout << _i << endl;
    }
    auto prev = sim[_i - 1];
    auto next = simulate(inputs, prev, s, _i - 1, streets_by_id);
    sim[_i] = next;
    //next.print(streets_by_id);

    for (const auto& [id, v] : next.inters) {
      if (s.count(id) == 0) {
        s[id] = {};
      }
      for (const auto& [street_id, count] : v) {
        if (s[id].count(street_id) == 0) {
          s[id][street_id] = count;
        }
        if (count > s[id][street_id]) {
          s[id][street_id] = count;
        }
      }
    }
  }
  Solution sol;
  sol.score = 1;

  fprintf(stdout, "Result\n");
  for (const auto& [int_id, inter] : s) {
    auto sched = Schedule();
    sched.intersection_id= int_id;

    fprintf(stdout, "Int %d:\n", int_id);
    std::vector<int> values;
    for (const auto& [street_id, n] : inter) {
      values.push_back(n);
    }
    int gcd_v = gcd(values);
    for (const auto& [street_id, n] : inter) {
      sched.times.push_back({
        n / gcd_v, street_id
      });
      fprintf(stdout, "%d -> %d\n", street_id, n);
    }
    sol.schedules.push_back(sched);
  }
  fprintf(stdout, "\n\n");

  return sol;
}

    Solution LocalSearch(const Solution &prev_best, const Inputs &inputs) {
        while (true) {
            auto result = prev_best;
            int i1 = rand() % result.schedules.size();
            auto &sched = result.schedules[i1];
            if (sched.times.size() == 1) {
                continue;
            }
            int type = rand() % 3;
            if (type == 0) {
                // swap
                int i2 = rand() % sched.times.size();
                int i3 = rand() % sched.times.size();
                auto tmp = sched.times[i2];
                sched.times[i2] = sched.times[i3];
                sched.times[i3] = tmp;
            } else if (type == 1) {
                // inc
                int i2 = rand() % sched.times.size();
                ++sched.times[i2].t;
            } else {
                // dec
                int i2 = rand() % sched.times.size();
                --sched.times[i2].t;
                if (sched.times[i2].t == 0) {
                    sched.times.erase(sched.times.begin() + i2);
                }
            }

            return result;
        }
    }

}  // namespace core2duo
