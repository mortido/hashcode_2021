#pragma once

#include "common.h"
#include <iostream>
#include <iterator>
#include <limits>
#include <vector>
#include <algorithm>
#include <unordered_set>
#include <unordered_map>

namespace mortido {
    const int NUM_THREADS = 6;
    struct Car {
        std::vector<int> path;
        int left_length = 0;
    };

    Solution Solve(const Inputs &inputs) {
        Solution solution;

        std::vector<std::vector<int>> filtered_paths;
        std::vector<Car> cars;
        for (auto &car_path:inputs.paths) {
//            int time = 0;
//            for (size_t path_i = 1; path_i < car_path.size(); path_i++) {
//                time += inputs.streets[car_path[path_i]].length;
//            }
//            if(time<=inputs.D){
            filtered_paths.push_back(car_path);
//            }else{
//                int u=0;
//            }
            Car car;
            car.path = car_path;
            std::reverse(car.path.begin(), car.path.end());
            car.path.pop_back();
            cars.push_back(car);
        }

//        std::unordered_map<double, long> streets_avg_counter;
//        for (auto &street:inputs.streets) {
//            streets_avg_counter[street.id] = 0;
//        }
//        for(int i=0;i<=inputs.D;i++){
//            std::unordered_map<double, long> current_counter;
//            for (auto &street:inputs.streets) {
//                current_counter[street.id] = 0;
//            }
//            for(auto& car:cars){
//                if(!car.path.size()){
//                    continue;
//                }
//
//                if(car.left_length){
//                    car.left_length--;
//                } else {
//                    current_counter[car.path.back()]++;
//                    car.path.pop_back();
//                    if(car.path.size()){
//                        car.left_length = inputs.streets[car.path.back()-1].length;
//                    }
//                }
//            }
//            for (auto &street:inputs.streets) {
//                streets_avg_counter[street.id] += current_counter[street.id];
//            }
//        }
//
//        for (auto &street:inputs.streets) {
//            streets_avg_counter[street.id] /= static_cast<double>(inputs.D);
//        }


        std::unordered_map<int, long> streets_out_counter;
        std::unordered_map<int, double> street_avg_idx;
//        std::unordered_map<int, long> streets_in_counter;
        for (auto &street:inputs.streets) {
            streets_out_counter[street.id] = 0;
            street_avg_idx[street.id] = 0.0;
//            streets_in_counter[street.id] = 0;
        }


        for (auto &car_path:filtered_paths) {
            for (size_t path_i = 0; path_i < car_path.size() - 1; path_i++) {
                streets_out_counter[car_path[path_i]]++;
                street_avg_idx[car_path[path_i]]+=path_i;
            }
//            for(size_t path_i=1;path_i<car_path.size();path_i++){
//                streets_in_counter[car_path[path_i]]++;
//            }
        }


        for (auto &street:inputs.streets) {
            if(streets_out_counter[street.id]){
                street_avg_idx[street.id] /= static_cast<double>(streets_out_counter[street.id]);
            }
//            streets_in_counter[street.id] = 0;
        }

        for (auto it = inputs.intersections.begin(); it != inputs.intersections.end(); it++) {
            auto &intersection_id = it->first;
            auto &intersection = it->second;
            double all = 0;
            double min_w = 0;
            std::vector<double> weights;
            for (auto s:intersection.streets_in) {
//                double c = static_cast<double>(streets_out_counter[s]) / static_cast<double>(inputs.streets[s-1].length);
                double c = static_cast<double>(streets_out_counter[s]);
                all += c;
                weights.push_back(c);

                if (c > 0) {
                    if (min_w == 0.0) {
                        min_w = c*5;
                    } else {
                        min_w = std::min(min_w, c*5);
                    }
                }
            }

            if (min_w > 0) {
                Schedule schedule;
                schedule.intersection_id = intersection_id;
                for (size_t s_i = 0; s_i < intersection.streets_in.size(); s_i++) {

                    double w = weights[s_i];
                    if (w > 0) {
                        LightTime lt;
                        auto s = intersection.streets_in[s_i];
                        lt.street_id = s;
//                        lt.t = 1;//streets_out_counter[s] / min_w;
//                        double c = static_cast<double>(streets_out_counter[s])/static_cast<double>(inputs.streets[s-1].length);
                        double c = static_cast<double>(streets_out_counter[s]);
//                        lt.t = std::round(c / min_w);
                        lt.t = std::ceil(c / min_w);
//                        lt.t = 1;
                        lt.t = std::min(lt.t, inputs.D);
//                        if(lt.t>0){
                            schedule.times.push_back(lt);
//                        }

                    }
                }

                sort(schedule.times.begin(), schedule.times.end(),
                     [&](const LightTime & a, const LightTime & b) -> bool
                     {
                         return street_avg_idx[a.street_id] < street_avg_idx[b.street_id];
                     });
                if (schedule.times.size()) {
                    solution.schedules.push_back(schedule);
                } else {
                    std::cout << "CAN'T FIND SCHEDULE FOR INTERSECTION " << intersection_id << std::endl;
                }

            }
        }

        return solution;
    }

    Solution Solve_E(const Solution &prev_best, const Inputs &inputs) {
        Solution solution;

        std::vector<std::vector<int>> filtered_paths;
        std::vector<Car> cars;
        for (auto &car_path:inputs.paths) {
//            int time = 0;
//            for (size_t path_i = 1; path_i < car_path.size(); path_i++) {
//                time += inputs.streets[car_path[path_i]].length;
//            }
//            if(time<=inputs.D){
            filtered_paths.push_back(car_path);
//            }else{
//                int u=0;
//            }
            Car car;
            car.path = car_path;
            std::reverse(car.path.begin(), car.path.end());
            car.path.pop_back();
            cars.push_back(car);
        }

//        std::unordered_map<double, long> streets_avg_counter;
//        for (auto &street:inputs.streets) {
//            streets_avg_counter[street.id] = 0;
//        }
//        for(int i=0;i<=inputs.D;i++){
//            std::unordered_map<double, long> current_counter;
//            for (auto &street:inputs.streets) {
//                current_counter[street.id] = 0;
//            }
//            for(auto& car:cars){
//                if(!car.path.size()){
//                    continue;
//                }
//
//                if(car.left_length){
//                    car.left_length--;
//                } else {
//                    current_counter[car.path.back()]++;
//                    car.path.pop_back();
//                    if(car.path.size()){
//                        car.left_length = inputs.streets[car.path.back()-1].length;
//                    }
//                }
//            }
//            for (auto &street:inputs.streets) {
//                streets_avg_counter[street.id] += current_counter[street.id];
//            }
//        }
//
//        for (auto &street:inputs.streets) {
//            streets_avg_counter[street.id] /= static_cast<double>(inputs.D);
//        }


        std::unordered_map<int, long> streets_out_counter;
        std::unordered_map<int, double> street_avg_idx;
//        std::unordered_map<int, long> streets_in_counter;
        for (auto &street:inputs.streets) {
            streets_out_counter[street.id] = 0;
            street_avg_idx[street.id] = 0.0;
//            street_avg_idx[street.id] = std::numeric_limits<double>::max();
//            streets_in_counter[street.id] = 0;
        }


        for (auto &car_path:filtered_paths) {
            double ppp = 0;
            for (size_t path_i = 0; path_i < car_path.size() - 1; path_i++) {
                streets_out_counter[car_path[path_i]]++;
                street_avg_idx[car_path[path_i]]+=ppp;
//                street_avg_idx[car_path[path_i]]=std::min(street_avg_idx[car_path[path_i]], ppp);
//                ppp+=inputs.streets[car_path[path_i]].length;
                ppp+=1;
            }
//            for(size_t path_i=1;path_i<car_path.size();path_i++){
//                streets_in_counter[car_path[path_i]]++;
//            }
        }


        for (auto &street:inputs.streets) {
            if(streets_out_counter[street.id]){
                street_avg_idx[street.id] /= static_cast<double>(streets_out_counter[street.id]);
            }
        }

        for (auto it = inputs.intersections.begin(); it != inputs.intersections.end(); it++) {
            auto &intersection_id = it->first;
            auto &intersection = it->second;
            double all = 0;
            double min_w = 0;
            std::vector<double> weights;
            for (auto s:intersection.streets_in) {
//                double c = static_cast<double>(streets_out_counter[s]) / static_cast<double>(inputs.streets[s-1].length);
                double c = static_cast<double>(streets_out_counter[s]);
                all += c;
                weights.push_back(c);

                if (c > 0) {
                    if (min_w == 0.0) {
                        min_w = c;
                    } else {
                        min_w = std::min(min_w, c);
                    }
                }
            }

            if (min_w > 0) {
                Schedule schedule;
                schedule.intersection_id = intersection_id;
                for (size_t s_i = 0; s_i < intersection.streets_in.size(); s_i++) {

                    double w = weights[s_i];
                    if (w > 0) {
                        LightTime lt;
                        auto s = intersection.streets_in[s_i];
                        lt.street_id = s;
//                        lt.t = 1;//streets_out_counter[s] / min_w;
//                        double c = static_cast<double>(streets_out_counter[s])/static_cast<double>(inputs.streets[s-1].length);
                        double c = static_cast<double>(streets_out_counter[s]);
                        lt.t = std::ceil(c / min_w);
//                        lt.t = 1;
                        lt.t = std::min(lt.t, inputs.D);
                        schedule.times.push_back(lt);
                    }
                }

                sort(schedule.times.begin(), schedule.times.end(),
                     [&](const LightTime & a, const LightTime & b) -> bool
                     {
                         return street_avg_idx[a.street_id] < street_avg_idx[b.street_id];
                     });
                if (schedule.times.size()) {
                    solution.schedules.push_back(schedule);
                } else {
                    std::cout << "CAN'T FIND SCHEDULE FOR INTERSECTION " << intersection_id << std::endl;
                }

            }
        }

        return solution;
    }

}  // namespace mortido
