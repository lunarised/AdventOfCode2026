#include "aoc.hpp"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace day06 {

void appendList(const std::string &line,
                std::vector<std::vector<int>> &cleanList) {
  if (line.empty())
    return;

  const char *cursor = line.data();
  const char *end = cursor + line.size();
  auto readNumber = [&]() {
    int number;
    const auto [next, error] = std::from_chars(cursor, end, number);
    if (error != std::errc{} || next == cursor)
      throw std::invalid_argument("Invalid node number.");
    cursor = next;
    if (number < 0)
      throw std::out_of_range("Node numbers must be nonnegative.");
    if (number >= static_cast<int>(cleanList.size()))
      cleanList.resize(number + 1);
    return number;
  };

  const int hub = readNumber();
  auto addNeighbour = [&](int from, int to) {
    if (from == to)
      return;
    auto &neighbours = cleanList[from];
    if (std::find(neighbours.begin(), neighbours.end(), to) == neighbours.end())
      neighbours.push_back(to);
  };

  while (cursor != end) {
    if (*cursor != '-' && *cursor != ',')
      throw std::invalid_argument("Expected '-' or ',' between node numbers.");
    ++cursor;
    const int other = readNumber();
    addNeighbour(hub, other);
    addNeighbour(other, hub);
  }
}

std::vector<std::vector<int>> grid = {};

int diagonalWalkSolve(const std::vector<std::vector<int>> &grid,
                      int currentTile, std::vector<int> &ignoredNodes) {
  int usefulNodes[2] = {0, 0};
  for (int listItem : grid[currentTile]) {
    if (ignoredNodes.end() ==
        std::find(ignoredNodes.begin(), ignoredNodes.end(), listItem)) {
      if (usefulNodes[0] == 0)
        usefulNodes[0] = listItem;
      else if (usefulNodes[1] == 0)
        usefulNodes[1] = listItem;
      else
        throw std::runtime_error("More than two useful nodes found.");
    }
  }
  ignoredNodes.push_back(currentTile);
  std::vector<int> common;
  for (int neighbour : grid[usefulNodes[0]]) {
    if (std::find(grid[usefulNodes[1]].begin(), grid[usefulNodes[1]].end(),
                  neighbour) != grid[usefulNodes[1]].end())
      common.push_back(neighbour);
  }

  ignoredNodes.push_back(usefulNodes[0]);
  ignoredNodes.push_back(usefulNodes[1]);
  for (int node : common) {
    if (ignoredNodes.end() ==
        std::find(ignoredNodes.begin(), ignoredNodes.end(), node))
      return node;
  }
  return -1;
}

std::string solve1(const aoc::Input &input) {
  std::vector<int> ignoredNodes = {};
  std::vector<std::vector<int>> cleanList = {};
  for (const auto &line : input) {
    appendList(line, cleanList);
  }
  int cornerValue = 0;
  for (std::size_t number = 0; number < cleanList.size(); ++number) {
    if (cleanList[number].size() == 2) { // We've found a corner
      cornerValue = number;
      break; // Stop after finding the first corner
    }
  }

  int nodeCount = std::count_if(
      cleanList.begin(), cleanList.end(), [](const auto &neighbours) {
        return !neighbours.empty();
      }); // I use indicies as Data, so clear empty ones
  int int_root = static_cast<int>(std::sqrt(nodeCount));
  for (int i = 0; i < (int_root - 1) / 2; ++i)
    cornerValue = diagonalWalkSolve(cleanList, cornerValue, ignoredNodes);
  return std::to_string(cornerValue);
}

int getUnknownNeighbour(int left, int top, int cornered,
                        const std::vector<std::vector<int>> &cleanList) {
  for (int neighbour : cleanList[left]) {
    for (int neighbour2 : cleanList[top]) {
      if (neighbour == neighbour2 && neighbour != cornered)
        return neighbour;
    }
  }
  return -1; // If no unknown neighbour is found
}

std::pair<int, int> getCoordsOfValue(const std::vector<std::vector<int>> &grid,
                                     int value) {
  for (int row = 0; row < static_cast<int>(grid.size()); ++row) {
    for (int col = 0; col < static_cast<int>(grid[row].size()); ++col) {
      if (grid[row][col] == value)
        return {col, row}; // x is the column; y is the row
    }
  }
  return {-1, -1}; // If the value is not found
}

std::vector<std::vector<int>>
constructGrid(const std::vector<std::vector<int>> &cleanList) {

  int nodeCount = std::count_if(
      cleanList.begin(), cleanList.end(), [](const auto &neighbours) {
        return !neighbours.empty();
      }); // I use indicies as Data, so clear empty ones
  int int_root = static_cast<int>(std::sqrt(nodeCount));
  int rows = int_root;
  int cols = int_root;
  std::vector<std::vector<int>> grid(rows, std::vector<int>(cols, 0));
  int cornerValue = 0;
  for (std::size_t number = 0; number < cleanList.size(); ++number) {
    if (cleanList[number].size() == 2) { // We've found a corner
      cornerValue = number;
      break; // Stop after finding the first corner
    }
  }
  grid[0][0] = cornerValue;
  grid[0][1] = cleanList[cornerValue][0]; // same row, next column
  grid[1][0] = cleanList[cornerValue][1]; // next row, same column

  for (int currentY = 2; currentY < rows; ++currentY) {
    for (int neighbour : cleanList[grid[currentY - 1][0]]) {

      // std::cout << "Checking neighbour " << neighbour << " for placement at
      // grid[" << currentY << "][0]\n";
      if (cleanList[neighbour].size() < 4 &&
          neighbour != grid[currentY - 2][0]) {
        grid[currentY][0] = neighbour;
        break;
      }
    }
  }

  for (int currentX = 2; currentX < cols; ++currentX) {
    for (int neighbour : cleanList[grid[0][currentX - 1]]) {
      if (cleanList[neighbour].size() < 4 &&
          neighbour != grid[0][currentX - 2]) {
        grid[0][currentX] = neighbour;
        break;
      }
    }
  }

  for (int row = 1; row < rows; ++row) {
    for (int col = 1; col < cols; ++col) {
      grid[row][col] = getUnknownNeighbour(
          grid[row][col - 1],     // left
          grid[row - 1][col],     // above
          grid[row - 1][col - 1], // already-filled upper-left
          cleanList);
    }
  }

  return grid;
}

using Point = std::pair<int, int>;

Point orient(Point point, bool swapAxes, int xSign, int ySign) {
  if (swapAxes) {
    std::swap(point.first, point.second);
  }
  return {xSign * point.first, ySign * point.second};
}

Point findPosition(const std::vector<std::vector<int>> &grid, int targetId,
                   Point requiredOne, Point requiredTwo, Point requiredThree) {
  const Point one = getCoordsOfValue(grid, 1);
  const Point two = getCoordsOfValue(grid, 2);
  const Point three = getCoordsOfValue(grid, 3);
  const Point target = getCoordsOfValue(grid, targetId);
  if (one.first < 0 || two.first < 0 || three.first < 0 || target.first < 0) {
    throw std::invalid_argument("A required light is missing from the grid.");
  }

  bool found = false;
  Point result;
  for (bool swapAxes : {false, true}) {
    for (int xSign : {-1, 1}) {
      for (int ySign : {-1, 1}) {
        const Point orientedOne = orient(one, swapAxes, xSign, ySign);
        const Point shift = {requiredOne.first - orientedOne.first,
                             requiredOne.second - orientedOne.second};
        auto placed = [&](Point point) {
          const Point oriented = orient(point, swapAxes, xSign, ySign);
          return Point{oriented.first + shift.first,
                       oriented.second + shift.second};
        };

        if (placed(two) != requiredTwo || placed(three) != requiredThree) {
          continue;
        }
        if (found) {
          throw std::runtime_error(
              "The anchor lights do not determine a unique orientation.");
        }
        result = placed(target);
        found = true;
      }
    }
  }

  if (!found) {
    throw std::runtime_error("No orientation matches the anchor lights.");
  }
  return result;
}

std::string solve2(const aoc::Input &input) {
  std::vector<std::vector<int>> cleanList;
  for (const auto &line : input)
    appendList(line, cleanList);

  const auto grid = constructGrid(cleanList);
  const Point answer = findPosition(grid, 2026, {47, 30}, {29, 59}, {56, 35});
  return std::to_string(answer.first) + "," + std::to_string(answer.second);
}

} // namespace day06
