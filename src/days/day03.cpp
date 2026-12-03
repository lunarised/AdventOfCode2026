#include "aoc.hpp"

#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
// Starter demo, not an Advent of Code puzzle answer.
// Part 1 counts nonempty lines; part 2 sums one integer per line.
namespace day03 {

std::string solve1(const aoc::Input &input) {
  int squareCount = 0;
  std::size_t lineCount = 0;
  std::size_t columnCount = 0;
  for (const auto &line : input) {
    columnCount = 0;
    for (const auto &c : line) {
      if (c == '#') {
        // Check Right
        for (std::size_t i = columnCount + 1; i < line.size(); i++) {
          if (line[i] == '#') { // We found another tree to the right
            std::size_t distance = i - columnCount;
            //   for( int r = lineCount + 1; r < input.size(); r++) {

            if (lineCount + distance < input.size() &&
                input[lineCount + distance][i] == '#' &&
                input[lineCount + distance][columnCount] == '#') {
              squareCount++;
            }
            // }
          }
        }
      }
      columnCount++;
    }
    lineCount++;
  }
  return std::to_string(squareCount);
}

std::string solve2(const aoc::Input &input) {
  int squareCount = 0;

  std::vector<std::pair<int, int>> treePositions;
  for (std::size_t lineCount = 0; lineCount < input.size(); lineCount++) {
    for (std::size_t columnCount = 0; columnCount < input[lineCount].size();
         columnCount++) {
      if (input[lineCount][columnCount] == '#') {
        treePositions.emplace_back(lineCount, columnCount);
      }
    }
  }
  for (std::size_t i = 0; i < treePositions.size(); i++) {
    for (std::size_t j = 0; j < treePositions.size(); j++) {
      if (i == j)
        continue; // Same Tree
      const auto treeDistanceX =
          treePositions[i].first - treePositions[j].first;
      const auto treeDistanceY =
          treePositions[i].second - treePositions[j].second;
      std::pair<int, int> treeCandidate1 = {
          treePositions[i].first - treeDistanceY,
          treePositions[i].second + treeDistanceX};
      std::pair<int, int> treeCandidate2 = {
          treePositions[j].first - treeDistanceY,
          treePositions[j].second + treeDistanceX};

      if (treeCandidate1.first >= 0 &&
          treeCandidate1.first < static_cast<int>(input.size()) &&
          treeCandidate1.second >= 0 &&
          treeCandidate1.second < static_cast<int>(input[0].size()) &&
          treeCandidate2.first >= 0 &&
          treeCandidate2.first < static_cast<int>(input.size()) &&
          treeCandidate2.second >= 0 &&
          treeCandidate2.second < static_cast<int>(input[0].size()) &&
          input[treeCandidate1.first][treeCandidate1.second] == '#' &&
          input[treeCandidate2.first][treeCandidate2.second] == '#') {
        squareCount++;
      }
    }
  }
  return std::to_string(
      squareCount /
      4); // Divide by four since every square is checked four times
}

} // namespace day03
