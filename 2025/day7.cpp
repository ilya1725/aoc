
#include <algorithm>
#include <charconv>
#include <cmath>
#include <deque>
#include <format>
#include <fstream>
#include <iostream>
#include <print>
#include <sstream>
#include <string_view>
#include <tuple>
#include <vector>
#include <queue>

#include <stdint.h>

namespace part_one {
    const std::vector<std::string> input1 = {".......S.......",
                                            "...............",
                                            ".......^.......",
                                            "...............",
                                            "......^.^......",
                                            "...............",
                                            ".....^.^.^.....",
                                            "...............",
                                            "....^.^...^....",
                                            "...............",
                                            "...^.^...^.^...",
                                            "...............",
                                            "..^...^.....^..",
                                            "...............",
                                            ".^.^.^.^.^...^.",
                                            "..............."};

    std::vector<std::string> get_input(const std::string & path) {
        std::ifstream file_in(path);
        if (!file_in) {
            std::exit(-1);
        }

        std::string line;
        std::vector<std::string> output;
        while (std::getline(file_in, line))
        {
            output.push_back(line);
        }
        return output;
    }

    // [X, Y]
    std::pair<uint8_t, uint8_t> find_begin(const std::vector<std::string> & input) {
        uint8_t X = 0;
        uint8_t Y = 0;

        for (uint8_t i=0; i<input[0].size(); i++) {
            if (input[0][i] == 'S') {
                X = i;
                break;
            }
        }
        return {X, Y};
    }

    bool is_duplicate(const std::deque<std::pair<uint8_t, uint8_t>> & my_queue, const std::pair<uint8_t, uint8_t> & target) {
        // any_of returns true if the lambda returns true for any element
        return std::any_of(my_queue.begin(), my_queue.end(), [&target](const auto& entry) {
            return entry == target;
        });
        return false;
    }
}

int main() {
    const auto input1_p1{part_one::get_input("./day7.input")};

    {
        uint64_t result{0};
        const auto begin1 = part_one::find_begin(part_one::input1);
        std::deque<std::pair<uint8_t, uint8_t>> deque1{};
        deque1.push_front({begin1.first, begin1.second+1});

        while (deque1.size() > 0) {
            auto point = deque1.back();
            deque1.pop_back();
            if(point.second == (part_one::input1.size()-1)) {
                continue;
            }

            point.second++;
            if (part_one::input1[point.second][point.first] == '^') {
                result++;
                if (point.first > 0) {
                    if (part_one::is_duplicate(deque1, {point.first-1, point.second}) == false) {
                        deque1.push_front({point.first-1, point.second});
                    }
                }
                if (point.first < (part_one::input1[0].size()-1)) {
                    if (part_one::is_duplicate(deque1, {point.first+1, point.second}) == false) {
                        deque1.push_front({point.first+1, point.second});
                    }
                }
            } else {
                if (part_one::is_duplicate(deque1, point) == false) {
                    deque1.push_front({point.first, point.second});
                }
            }
        }
        std::cout << "Total 1.1: " << result << std::endl;

        uint64_t result2{0};
        const auto begin2 = part_one::find_begin(input1_p1);
        std::deque<std::pair<uint8_t, uint8_t>> deque2{};
        deque2.push_front({begin2.first, begin2.second+1});

        while (deque2.size() > 0) {
            auto point = deque2.back();
            deque2.pop_back();
            if(point.second == (input1_p1.size()-1)) {
                continue;
            }

            point.second++;
            if (input1_p1[point.second][point.first] == '^') {
                result2++;
                if (point.first > 0) {
                    if (part_one::is_duplicate(deque2, {point.first-1, point.second}) == false) {
                        deque2.push_front({point.first-1, point.second});
                    }
                }
                if (point.first < (input1_p1[0].size()-1)) {
                    if (part_one::is_duplicate(deque2, {point.first+1, point.second}) == false) {
                        deque2.push_front({point.first+1, point.second});
                    }
                }
            } else {
                if (part_one::is_duplicate(deque2, point) == false) {
                    deque2.push_front({point.first, point.second});
                }
            }
        }

        // 1555
        std::cout << "Total 1.2: " << result2 << std::endl;
    }

    {
        uint64_t result{0};
        // const auto bunches = part_two::find_begin(part_one::input1);

    }
    return 0;
}