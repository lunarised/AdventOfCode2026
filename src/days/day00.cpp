#include "aoc.hpp"

#include <sstream>
#include <stdexcept>
#include <string>

// Starter demo, not an Advent of Code puzzle answer.
// Part 1 counts nonempty lines; part 2 sums one integer per line.
namespace day00 {

std::string solve1(const aoc::Input& input) {
  long long count = 0;
  for (const auto& line : input) {
    if (!line.empty()) ++count;
  }
  return std::to_string(count);
}

std::string solve2(const aoc::Input& input) {
  long long sum = 0;
  for (const auto& line : input) {
    if (line.empty()) continue;
    std::istringstream number(line);
    long long value;
    char extra;
    if (!(number >> value) || (number >> extra)) {
      throw std::invalid_argument("Enter one integer per nonempty line.");
    }
    sum += value;
  }

  return std::to_string(sum);
}

}  // namespace day00
