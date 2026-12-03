#include "aoc.hpp"

#include <string>
#include <vector>

namespace day02 {

std::vector<char> loop = {'r', 'o', 'y', 'g', 'b', 'v',
                          'r', 'o', 'y', 'g', 'b', 'v'};
std::string solve1(const aoc::Input &input) {
  int distance = 0;
  for (const auto &line : input) {
    int robotLastPosition = 0;
    for (const auto &c : line) {
      for (int i = 0; i < static_cast<int>(loop.size()); ++i) {
        if (c == loop[i] && i > robotLastPosition) {
          distance += i - robotLastPosition;
          robotLastPosition = i % 6;
          break;
        }
      }
    }
  }
  return std::to_string(distance);
}

std::string solve2(const aoc::Input &input) {
  int distance = 0;
  for (const auto &line : input) {
    int colorCounts[6] = {0};
    for (const auto &c : line) {
      if (c == 'r') {
        colorCounts[0]++;
      }
      if (c == 'o') {
        colorCounts[1]++;
      }
      if (c == 'y') {
        colorCounts[2]++;
      }
      if (c == 'g') {
        colorCounts[3]++;
      }
      if (c == 'b') {
        colorCounts[4]++;
      }
      if (c == 'v') {
        colorCounts[5]++;
      }
    }
    for (int i = 0; i < 6; ++i) {
      if (colorCounts[i] > 0) {
        distance += (colorCounts[i] - 1) * 6;
      }
    }
    if (colorCounts[0] != 0) { // Robot always starts red, so need to account
                               // for moving to the first red
      distance += 6;
    }
    int lastColor = 6;
    for (int i = 5; i > 0; --i) {
      if (colorCounts[i] != 0) {
        distance += (i - lastColor + 6) % 6;
        lastColor = i;
      }
    }
  }
  return std::to_string(distance);
}
} // namespace day02
