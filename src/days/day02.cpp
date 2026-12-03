#include "aoc.hpp"

#include <string>
#include <vector>
#include <array>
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

std::string solve1Branchless(const aoc::Input& input) {
  static constexpr auto colorIndex = [] {
    std::array<int, 256> index{};
    index.fill(6);  // Unknown characters are ignored.
    index['r'] = 0;
    index['o'] = 1;
    index['y'] = 2;
    index['g'] = 3;
    index['b'] = 4;
    index['v'] = 5;
    return index;
  }();

  // row: current colour. Column: next colour; column 6 is stray characters not mapped.
  static constexpr int steps[6][7] = {
      {6, 1, 2, 3, 4, 5, 0},
      {5, 6, 1, 2, 3, 4, 0},
      {4, 5, 6, 1, 2, 3, 0},
      {3, 4, 5, 6, 1, 2, 0},
      {2, 3, 4, 5, 6, 1, 0},
      {1, 2, 3, 4, 5, 6, 0},
  };

  int distance = 0;
  for (const auto& line : input) {
    int position = 0;
    for (unsigned char c : line) {
      const int next = colorIndex[c];
      distance += steps[position][next];
      position += (next != 6) * (next - position);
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
