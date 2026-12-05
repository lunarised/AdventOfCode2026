#include "aoc.hpp"

#include <array>
#include <sstream>
#include <stdexcept>
#include <stdio.h>
#include <string>
namespace day01 {

std::string solve1(const aoc::Input &input) {
  std::array<int, 1000> buckets{};

  for (const auto &line : input) {
    const int value = std::stoi(line);
    if (value < 0 || value >= static_cast<int>(buckets.size())) {
      throw std::out_of_range("Day 1 input value is outside the bucket range.");
    }
    buckets[value]++;
  }
  int top1 = 0;
  int top2 = 0;
  int top3 = 0;
  for (const auto &count : buckets) {
    if (count > buckets[top1]) {
      top3 = top2;
      top2 = top1;
      top1 = &count - &buckets[0];
    } else if (count > buckets[top2]) {
      top3 = top2;
      top2 = &count - &buckets[0];
    } else if (count > buckets[top3]) {
      top3 = &count - &buckets[0];
    }
  }

  return std::to_string(top1 * top2 * top3);
}

int branchless_max(int a, int b) { return a ^ ((a ^ b) & -(a < b)); }
int branchless_min(int a, int b) { return b ^ ((a ^ b) & -(a < b)); }

std::string solve1Branchless(const aoc::Input &input) {

  std::array<int, 1000> buckets{};
  int top1 = 0, top2 = 0, top3 = 0;
  auto max_bucket = [&](int a, int b, bool force) {
    const int mask = -int(force | (buckets[a] > buckets[b]));
    return b ^ ((a ^ b) & mask);
  };

  auto min_bucket = [&](int a, int b, bool force) {
    const int mask = -int(force | (buckets[a] > buckets[b]));
    return a ^ ((a ^ b) & mask);
  };
  for (const auto &line : input) {
    const int value = std::stoi(line);
    if (value < 0 || value >= static_cast<int>(buckets.size())) {
      throw std::out_of_range("Day 1 input value is outside the bucket range.");
    }
    ++buckets[value];
  }
  for (int i = 0; i < static_cast<int>(buckets.size()); ++i) {
    int carry = i; // A bucket index
    bool promoted = false;

    auto insert = [&](int &top) {
      const int old = top;
      const bool take = promoted | (buckets[carry] > buckets[old]);
      const int next = min_bucket(carry, old, promoted);
      top = max_bucket(carry, old, promoted);
      carry = next;
      promoted = take;
    };

    insert(top1);
    insert(top2);
    insert(top3);
  }
  return std::to_string(top1 * top2 * top3);
}

std::string solve2(const aoc::Input &input) {
  std::array<int, 1000> buckets{};

  for (const auto &line : input) {
    const int value = std::stoi(line);
    if (value < 0 || value >= static_cast<int>(buckets.size())) {
      throw std::out_of_range("Day 1 input value is outside the bucket range.");
    }
    buckets[value]++;
  }
  int bot1 = -1;
  int bot2 = -1;
  int bot3 = -1;
  for (int value = 0; value < static_cast<int>(buckets.size()); ++value) {
    const int count = buckets[value];
    if (count == 0)
      continue;
    if (bot1 < 0 || count < buckets[bot1]) {
      bot3 = bot2;
      bot2 = bot1;
      bot1 = value;
    } else if (bot2 < 0 || count < buckets[bot2]) {
      bot3 = bot2;
      bot2 = value;
    } else if (bot3 < 0 || count < buckets[bot3]) {
      bot3 = value;
    }
  }

  if (bot3 < 0) {
    throw std::invalid_argument("Day 1 needs at least three distinct values.");
  }

  return std::to_string(bot1 * bot2 * bot3);
}

} // namespace day01
