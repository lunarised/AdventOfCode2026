#pragma once

#include <string>
#include <string_view>

namespace aoc {

struct Result {
  std::string part1;
  std::string part2;
};

bool solve_day(std::string_view day, std::string_view input, Result& result);
std::string_view available_days();

}  // namespace aoc
