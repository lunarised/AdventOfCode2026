#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace aoc {

using Input = std::vector<std::string>;
using Solve = std::string (*)(const Input&);

struct TimedAnswer {
  std::string answer;
  double ms;
  unsigned runs;
};

struct VariantResult {
  int part;
  std::string name;
  std::string answer;
  double ms;
  unsigned runs;
};

struct Result {
  std::string part1;
  std::string part2;
  double part1_ms = 0;
  double part2_ms = 0;
  unsigned part1_runs = 1;
  unsigned part2_runs = 1;
  std::vector<VariantResult> variants;
};

Input split_lines(std::string_view input);
TimedAnswer time_solve(Solve solve, const Input& input);
bool solve_day(std::string_view day, const Input& input, Result& result);
std::string_view available_days();

}  // namespace aoc
