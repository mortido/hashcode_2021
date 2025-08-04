#pragma once

// Add all common headers and common functions.
#include <algorithm>
#include <array>
#include <atomic>
#include <cassert>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <functional>
#include <iostream>
#include <iterator>
#include <map>
#include <memory>
#include <numeric>  // std::iota
#include <queue>
#include <deque>
#include <list>

#ifdef __linux__
#include <omp.h>
#endif

#include <random>
#include <set>
#include <sstream>
#include <string>
#include <string.h>  // old string
#include <unistd.h>
#include <unordered_map>
#include <unordered_set>
#include <vector>

// Allows to print standard containers into console like
// vector<pair<int>> a = {{1, 1}, {2, 2}, {3, 3}};
// cout << a << endl;
#include "prettyprint.h"

using namespace std;

#define forn(i, n) for (int i = 0; i < static_cast<int>(n); i++)

#define ASSERT(condition, message)                                       \
  do {                                                                   \
    if (!(condition)) {                                                  \
      std::cerr << "Assertion `" #condition "` failed in " << __FILE__   \
                << " line " << __LINE__ << ": " << message << std::endl; \
      std::terminate();                                                  \
    }                                                                    \
  } while (false)


struct Street {
  int from;
  int to;
  int id;
  int length;
};

struct Intersection {
    int id;
    std::vector<int> streets_in;
    std::vector<int> streets_out;
};

struct Inputs {
  std::string filename;
  int D;
  int I;
  int S;
  int V;
  int F;
  std::vector<std::vector<int>> paths;
  std::vector<Street> streets;
  std::unordered_map<int, Intersection> intersections;
  std::unordered_map<string, int> cache;
  std::unordered_map<int, string> reverse_cache;
};

struct LightTime {
  int t;
  int street_id;
};
struct Schedule {
  int intersection_id;
  std::vector<LightTime> times;
};
struct Solution {
  int64_t score = 0;
  string filename;
  std::vector<Schedule> schedules;
};


Inputs ReadInputs(const string& filename) {
  int global_id = 0;

  Inputs inputs;
  inputs.filename = filename;
  ifstream fin(filename);
  if (!fin) {
    cerr << "FILED: File " << filename << " not found" << endl;
    exit(1);
  }

  fin >> inputs.D;
  fin >> inputs.I;
  fin >> inputs.S;
  fin >> inputs.V;
  fin >> inputs.F;

  forn(i, inputs.S) {
    int b, e, l;
    fin >> b >> e;
    std::string name;
    fin >> name;

    if (inputs.cache.count(name) == 0) {
      inputs.cache[name] = global_id;
      inputs.reverse_cache[global_id] = name;
      ++global_id;
    }
    fin >> l;
    inputs.streets.push_back({
      b, e, inputs.cache[name], l
    });

      if (inputs.intersections.find(b) == inputs.intersections.end()) {
          Intersection inter;
          inter.id = b;
          inputs.intersections[b] = inter;
      }

      if (inputs.intersections.find(e) == inputs.intersections.end()) {
          Intersection inter;
          inter.id = e;
          inputs.intersections[e] = inter;
      }

      inputs.intersections[b].streets_out.push_back(inputs.cache[name]);
      inputs.intersections[e].streets_in.push_back(inputs.cache[name]);
  }
  assert(inputs.S == inputs.cache.size());

  forn(i, inputs.V) {
    int p;
    fin >> p;
    inputs.paths.push_back({});
    forn(j, p) {
      std::string k;
      fin >> k;
      assert(inputs.cache.count(k) > 0);
      int string_id = inputs.cache[k];
      inputs.paths.back().push_back(string_id);
    }
  }

  return inputs;
}

int CalcTimeToGreen(
    const Schedule& sl, const Inputs& it,
    int street_id, int time) {
  ASSERT(time >= 0, "time must be positive");
  // all red.
  if (sl.times.empty()) {
    return -1;
  }

  int period = 0;
  forn(i, sl.times.size()) {
    auto& lt = sl.times[i];
    ASSERT(1 <= lt.t && lt.t <= it.D, "light time " + to_string(lt.t) + " is wrong");
    period += lt.t;
  }
  ASSERT(period >= 1, "period must be positive");
  
  int ntime = time % period;
  int ctime = 0;
  forn(i, sl.times.size()) {
    auto& lt = sl.times[i];
    if (lt.street_id == street_id) {
      if (ctime <= ntime && ntime < ctime + lt.t) {
        return 0;
      } else if (ntime < ctime) {
        return ctime - ntime;
      } else {
        ASSERT(ntime >= ctime + lt.t, "ntime must be greater");
        return (period - ntime) + ctime;
      }
      return period - ctime;
    }
    ctime += lt.t;
  }

  ASSERT(false, "no such street_id " + to_string(street_id) + " in schedule");
}
int64_t Evaluate(const Solution& sol, const Inputs& it) {
  //chrono::steady_clock::time_point start_time = chrono::steady_clock::now();
  int64_t score = 0;
  using CarId = int;
  using StreetId = int;
  using ScheduleId = int;
  vector<ScheduleId> street_to_schedule(it.streets.size(), -1);
  forn(sl_id, sol.schedules.size()) {
    auto& sl = sol.schedules[sl_id];
    for (auto& tl : sl.times) {
      ASSERT(
          street_to_schedule.at(tl.street_id) == -1,
          "street " + to_string(tl.street_id) + " has multiple schedules");
      street_to_schedule[tl.street_id] = sl_id;
    }
  }

  auto& paths = it.paths;
  auto& schedules = sol.schedules;
  vector<deque<CarId>> ridding_cars(it.D + 1);
  vector<deque<CarId>> waiting_cars(it.D + 1);
  vector<int> car_to_path(paths.size(), 0);
  forn(car_id, paths.size()) {
    waiting_cars.at(0).push_back(car_id);
  }

  forn(current_time, it.D + 1) {
    while (!ridding_cars[current_time].empty()) {
      int car_id = ridding_cars[current_time].front();
      ridding_cars[current_time].pop_front();
      if (car_to_path[car_id] == paths[car_id].size() - 1) {
        score += it.F + (it.D - current_time);
        continue;
      }
      waiting_cars[current_time].push_back(car_id);
    }

    vector<bool> is_first(it.streets.size(), true);

    while (!waiting_cars[current_time].empty()) {
      int car_id = waiting_cars[current_time].front();
      waiting_cars[current_time].pop_front();
      int street_id = paths[car_id][car_to_path[car_id]];
      auto sl_id = street_to_schedule[street_id];
      if (sl_id == -1) {
        continue;
      }
      // std::cerr << "sl_id " << sl_id << endl;
      auto& sl = schedules[sl_id];
      auto time_to_green = CalcTimeToGreen(sl, it, street_id, current_time) ;
      if (time_to_green == -1) {
        continue;
      }

      //++order.at(street_id);
      int next_street_id = paths[car_id][car_to_path[car_id] + 1];
      int ride_time = current_time + it.streets[next_street_id].length;

      if (is_first[street_id] && time_to_green == 0 && ride_time <= it.D) {
        is_first[street_id] = false;
        ++car_to_path[car_id];
        ridding_cars[ride_time].push_back(car_id);
        continue;
      } 

      if (is_first[street_id] && time_to_green == 0 && ride_time > it.D) {
        continue;
      }

      int wait_time = current_time + max(1, time_to_green);
      if (wait_time <= it.D) {
        waiting_cars[wait_time].push_back(car_id);
      }
    }
  }

  //std::chrono::steady_clock::time_point end_time = std::chrono::steady_clock::now();
  //cerr << "evaluation new took time " << chrono::duration_cast<chrono::milliseconds>(end_time - start_time).count() << endl;
  return score;
}

int64_t EvaluateOld(const Solution& sol, const Inputs& it) {
  chrono::steady_clock::time_point start_time = chrono::steady_clock::now();
  int64_t score = 0;

  using CarId = int;
  using StreetId = int;
  using ScheduleId = int;

  unordered_map<StreetId, ScheduleId> street_to_schedule;
  forn(sl_id, sol.schedules.size()) {
    auto& sl = sol.schedules[sl_id];
    for (auto& tl : sl.times) {
      ASSERT(
          street_to_schedule.count(tl.street_id) == 0,
          "street " + to_string(tl.street_id) + " has multiple schedules");
      street_to_schedule[tl.street_id] = sl_id;
    }
  }
  unordered_map<StreetId, deque<CarId>> crosses;
  struct Task {
    int time;
    int car_id;
    // ended here
    int street_id;
    int pending;
    int node_id;
  };

  auto cmp = [](const Task& lhs, const Task& rhs) {
    if (lhs.time != rhs.time) {
      return lhs.time >= rhs.time;
    }
    if (lhs.pending != rhs.pending) {
      return lhs.pending >= rhs.pending;
    }
    return lhs.car_id >= rhs.car_id;
  };
  std::priority_queue<Task, std::vector<Task>, decltype(cmp)> tasks(cmp);
  forn(car_id, it.paths.size()) {
    ASSERT(!it.paths.empty(), "car id " + to_string(car_id) + " path is empty");
    // cerr << "car_id " << car_id << " street " << it.paths[car_id].front() <<endl;
    tasks.push(Task{
        .time=0,
        .car_id=car_id,
        .street_id = it.paths[car_id].front(),
        .pending=0,
        .node_id=0,
    });
  }
  cerr << "number of tasks " << tasks.size() << endl;

  auto print_path = [&](int car_id) mutable {
    cerr << "paths " << car_id << endl;
    cerr << "streets ids: ";
    for (auto street_id : it.paths[car_id]) {
      cerr << street_id << " ";
    }
    cerr << endl;
    cerr << endl;
  };

  auto print_task = [&](const Task& task) mutable {
    cerr << "task " << task.car_id
         << " time " << task.time
         << " pending " << task.pending
         << " street_id " << task.street_id
         << " node_id " << task.node_id << endl;
  };

  auto print_crosses = [&]() mutable {
    cerr << "crosses:" << endl;
    for (auto& [street_id, queue] : crosses) {
      if (queue.empty()) {
        continue;
      }
      cerr << "street_id " << street_id << endl;
      cerr << "car_ids: ";
      for (auto& car_id : queue) {
        cerr << car_id << " ";
      }
      cerr << endl;
    }
    
    cerr << endl;
    cerr << endl;
  };

  while (!tasks.empty()) {
    int current_time = tasks.top().time;
    if (current_time > it.D) {
      break;
    }

    while (!tasks.empty() && tasks.top().time == current_time && tasks.top().pending == 0) {
      Task task = std::move(tasks.top());
      tasks.pop();
      crosses[task.street_id].push_back(task.car_id);
      task.pending = 1;
      tasks.push(std::move(task));
    }

    unordered_set<StreetId> moved;
    while (!tasks.empty() && tasks.top().time == current_time && tasks.top().pending == 1) {
      Task task = std::move(tasks.top());
      tasks.pop();
      ASSERT(!crosses[task.street_id].empty(), "must be on that cross");
      if (street_to_schedule.count(task.street_id) == 0) {
        // means always red
        continue;
      }

      auto sl_id = street_to_schedule[task.street_id];
      auto& sl = sol.schedules.at(sl_id);
      auto time_to_green = CalcTimeToGreen(sl, it, task.street_id, current_time) ;
      if (time_to_green == -1) {
        // means always red
        continue;
      }

      if (moved.count(task.street_id) == 0 &&
          crosses[task.street_id].front() == task.car_id &&
          time_to_green == 0) {
        moved.insert(task.street_id);
        crosses[task.street_id].pop_front();
        ++task.node_id;
        task.street_id = it.paths.at(task.car_id).at(task.node_id);
        task.time = current_time + it.streets.at(task.street_id).length;
        if (task.node_id == it.paths[task.car_id].size() - 1) {
          if (task.time <= it.D) {
            score += it.F + (it.D - task.time);
          }
        } else {
          task.pending = 0;
          tasks.push(std::move(task));
        }
        continue;
      } 

      task.time = current_time + max(1, time_to_green);
      tasks.push(std::move(task));
    }
  }
  
  std::chrono::steady_clock::time_point end_time = std::chrono::steady_clock::now();
  //cerr << "evaluation old took time " << chrono::duration_cast<chrono::milliseconds>(end_time - start_time).count() << endl;
  return score;
}



void SaveSolution(const Inputs& inp, const Solution &sol, const string &filename) {
  ofstream fout(filename);

  fout << sol.schedules.size() << endl;
  for (const auto& sched : sol.schedules) {
    fout << sched.intersection_id << endl;
    fout << sched.times.size() << endl;
    for (const auto& t : sched.times) {
      fout << inp.reverse_cache.at(t.street_id) << " " << t.t  << endl;
    }
  }
}

bool ReadSolution(const Inputs& inp, Solution &solution, const string &filename) {
  ifstream fin(filename);
  if (!fin) {
    return false;
  }

  int sched_size;
  fin >> sched_size;
  solution.schedules.resize(sched_size);

  forn(i, sched_size) {
    int id, time_size;
    fin >> id;
    fin >> time_size;
    solution.schedules[i].intersection_id = id;
    solution.schedules[i].times.resize(time_size);
    forn(k, time_size) {
      std::string name;
      int time;
      fin >> name;
      fin >> time;
      assert(inp.cache.count(name) > 0);
      solution.schedules[i].times[k].street_id = inp.cache.at(name);
      solution.schedules[i].times[k].t = time;
    }
  }

  return true;
}
