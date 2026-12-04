#include "aoc.hpp"

#include <sstream>
#include <stdexcept>
#include <string>
#include <stdio.h>

// Starter demo, not an Advent of Code puzzle answer.
// Part 1 counts nonempty lines; part 2 sums one integer per line.

namespace day04 {
bool checkAllMultiple(const std::string &line, std::size_t repeatingInstructionCount, std::size_t startingIndex) {
    bool success = true;
    char forcedChar = ' ';
    for (std::size_t index = startingIndex; index < line.size(); index+= repeatingInstructionCount) {
            if (forcedChar == ' ' && line[index] != '?') {
                forcedChar = line[index];
            }
            if (forcedChar != ' ' && line[index] != '?' && line[index] != forcedChar) {
                success = false;
                break;
            }
        }
        return success;
    }


std::string solve1(const aoc::Input &input) {
  long long price = 0;
  for (const auto &line : input) {

    for (std::size_t repeatingInstructionCount = 1;
         repeatingInstructionCount <= line.size(); repeatingInstructionCount++) {
      bool solved = true;
      for (std::size_t charIndex = 0;
           charIndex < line.size() - repeatingInstructionCount; charIndex++) {

        if (!(line[charIndex] == line[charIndex + repeatingInstructionCount] ||
              line[charIndex] == '?' ||
              checkAllMultiple(line, repeatingInstructionCount, charIndex))) {
          solved = false;
          break;
        }
      }
      if (solved) {
        price += repeatingInstructionCount;
        break; // Stop checking further repeatingInstructionCount for this line since we found a solution.
      }
    }
}
    return std::to_string(price);
}
std::string solve2(const aoc::Input &input) { 
    std::string barcode;
for (const auto& line : input) {
    barcode += line;
}
    return solve1({barcode}); }
} // namespace day04
