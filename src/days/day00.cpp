#include "aoc.hpp"

#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>

// Starter demo, not an Advent of Code puzzle answer.
// Part 1 counts nonempty lines; part 2 sums one integer per line.
namespace day00 {

aoc::Result solve(std::string_view input) {
  std::istringstream lines{std::string(input)};
  std::string line;
  long long count = 0;
  long long sum = 0;

  while (std::getline(lines, line)) {
    if (line.empty()) continue;
    std::istringstream number(line);
    long long value;
    char extra;
    if (!(number >> value) || (number >> extra)) {
      throw std::invalid_argument("Enter one integer per nonempty line.");
    }
    ++count;
    sum += value;
  }

  return {std::to_string(count), std::to_string(sum)};
}

}  // namespace day00
