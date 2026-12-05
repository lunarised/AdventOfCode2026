#include "aoc.hpp"

#include <array>
#include <string>
namespace day04 {
bool checkAllMultiple(const std::string &line,
                      std::size_t repeatingInstructionCount,
                      std::size_t startingIndex) {
  bool success = true;
  char forcedChar = ' ';
  for (std::size_t index = startingIndex; index < line.size();
       index += repeatingInstructionCount) {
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

bool checkAllMultipleBranchless(const std::string &line,
                                std::size_t repeatingInstructionCount,
                                std::size_t startingIndex) {
  static constexpr auto symbolMask = [] {
    std::array<unsigned, 256> mask{};
    mask['r'] = 1u << 0;
    mask['o'] = 1u << 1;
    mask['y'] = 1u << 2;
    mask['g'] = 1u << 3;
    mask['b'] = 1u << 4;
    mask['v'] = 1u << 5;
    // '?' remains zero.
    return mask;
  }();

  unsigned seen = 0;
  for (std::size_t index = startingIndex; index < line.size();
       index += repeatingInstructionCount) {
    seen |= symbolMask[static_cast<unsigned char>(line[index])];
  }

  return (seen & (seen - 1u)) == 0;
}

std::string solve1(const aoc::Input &input) {
  long long price = 0;
  for (const auto &line : input) {

    for (std::size_t repeatingInstructionCount = 1;
         repeatingInstructionCount <= line.size();
         repeatingInstructionCount++) {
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
        break; // Stop checking further repeatingInstructionCount for this line
               // since we found a solution.
      }
    }
  }
  return std::to_string(price);
}

std::string solve1NearlyBranchless(const aoc::Input &input) {
  long long price = 0;

  for (const auto &line : input) {
    for (std::size_t period = 1; period <= line.size(); ++period) {
      bool valid = true;

      for (std::size_t offset = 0; offset < period; ++offset) {
        valid &= checkAllMultipleBranchless(line, period, offset);
      }

      if (valid) {
        price += period;
        break;
      }
    }
  }

  return std::to_string(price);
}

std::string solve1OptimizedForSolve2(const aoc::Input &input) {
  long long price = 0;

  for (const auto &line : input) {
    for (std::size_t period = 1; period <= line.size(); ++period) {
      bool valid = true;
      for (std::size_t offset = 0; offset < period; ++offset) {
        if (!checkAllMultiple(line, period, offset)) {
          valid = false;
          break;
        }
      }
      if (valid) {
        price += period;
        break;
      }
    }
  }

  return std::to_string(price);
}

std::string solve2(const aoc::Input &input) {
  std::string barcode;
  for (const auto &line : input) {
    barcode += line;
  }
  return solve1({barcode});
}

std::string solve2NearlyBranchless(const aoc::Input &input) {
  std::string barcode;
  for (const auto &line : input) {
    barcode += line;
  }
  return solve1NearlyBranchless({barcode});
}

std::string solve2OptimizedForSolve2(const aoc::Input &input) {
  std::string barcode;
  for (const auto &line : input) {
    barcode += line;
  }
  return solve1OptimizedForSolve2({barcode});
}
} // namespace day04
