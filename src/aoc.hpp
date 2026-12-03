#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace aoc {

using Input = std::vector<std::string>;

struct VariantResult {
  int part;
  std::string name;
  std::string answer;
  double ms;
};

struct Result {
  std::string part1;
  std::string part2;
  double part1_ms = 0;
  double part2_ms = 0;
  std::vector<VariantResult> variants;
};

Input split_lines(std::string_view input);
bool solve_day(std::string_view day, const Input& input, Result& result);
std::string_view available_days();

}  // namespace aoc
