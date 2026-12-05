#include "aoc.hpp"

#include <sstream>

#include <iostream>
#include <queue>
#include <set>
#include <string>

// Starter demo, not an Advent of Code puzzle answer.
// Part 1 counts nonempty lines; part 2 sums one integer per line.
namespace day05 {

int handleCommand(const std::string &command, int number) {
  if (command == "bksp") {
    number = number / 10; // remove the last digit, simulating backspace
  } else if (command == "oct") {
    std::stringstream ss;
    ss << std::oct << number;
    std::string octalNum = ss.str();
    number = std::stoi(octalNum);
  } else if (command[0] == '*') {
    int inputNumber = std::stoi(command.substr(1));
    number *= inputNumber;
  } else if (command[0] == '/') {
    int inputNumber = std::stoi(command.substr(1));
    number /= inputNumber;
  } else if (command.substr(1, 2) == "->") {
    char find = command[0];
    char replace = command[3];
    std::string numberStr = std::to_string(number);
    std::string newNumber;
    for (char &num : numberStr) {
      if (num == find)
        newNumber += replace;
      else
        newNumber += num;
    }

    number = std::stoi(newNumber);
  } else {
    number *= 10;
    number += std::stoi(command);
  }

  return number;
}

std::string solve1(const aoc::Input &input) {
  int count = 0;
  std::string inputString = input.front();
  std::vector<std::string> commandbank;

  std::size_t pos = 0;

  while ((pos = inputString.find('[', pos)) != std::string::npos) {
    std::size_t end = inputString.find(']', pos);
    if (end == std::string::npos)
      break;

    // Add the substring directly to the vector
    commandbank.emplace_back(inputString.substr(pos + 1, end - pos - 1));
    pos = end + 1;
  }

  std::set<int> seenNumbers;

  for (const auto &command : commandbank) {
    int firstResponse = handleCommand(command, 0);
    seenNumbers.insert(firstResponse);
    for (const auto &secondCommand : commandbank) {
      int secondResponse = handleCommand(secondCommand, firstResponse);
      seenNumbers.insert(secondResponse);
      for (const auto &thirdCommand : commandbank) {
        int thirdResponse = handleCommand(thirdCommand, secondResponse);
        seenNumbers.insert(thirdResponse);
      }
    }
  }
  for (const auto &num : seenNumbers) {
    count += num;
  }
  return std::to_string(count);
}

int handleCommand4Digits(const std::string &command, int number) {
  int input = number;
  if (command == "bksp") {
    number = number / 10; // remove the last digit, simulating backspace
  } else if (command == "oct") {
    std::stringstream ss;
    ss << std::oct << number;
    std::string octalNum = ss.str();
    number = std::stoi(octalNum);
  } else if (command[0] == '*') {
    int inputNumber = std::stoi(command.substr(1));
    number *= inputNumber;
  } else if (command[0] == '/') {
    int inputNumber = std::stoi(command.substr(1));
    number /= inputNumber;
  } else if (command.substr(1, 2) == "->") {
    char find = command[0];
    char replace = command[3];
    std::string numberStr = std::to_string(number);
    std::string newNumber;
    for (char &num : numberStr) {
      if (num == find)
        newNumber += replace;
      else
        newNumber += num;
    }

    number = std::stoi(newNumber);
  } else {
    number *= 10;
    number += std::stoi(command);
  }
  if (number > 9999) {
    return input; // if number exceeds 9999, return the original input
  }
  return number;
}

void recursiveDive(const std::vector<std::string> &commandbank, int number,
                   std::set<int> &seenNumbers) {
  if (seenNumbers.find(number) == seenNumbers.end()) {
    seenNumbers.insert(number);
  } else {
    return;
  }
  for (const auto &command : commandbank) {
    int newNumber = handleCommand4Digits(command, number);
    recursiveDive(commandbank, newNumber, seenNumbers);
  }
}

void recursiveDiveWithArraySeen(const std::vector<std::string> &commandbank,
                                int number, bool seenNumbers[10000]) {
  if (!seenNumbers[number]) {
    seenNumbers[number] = true;
  } else {
    return;
  }
  for (const auto &command : commandbank) {
    int newNumber = handleCommand4Digits(command, number);
    recursiveDiveWithArraySeen(commandbank, newNumber, seenNumbers);
  }
}

std::string solve2(const aoc::Input &input) {
  int count = 0;
  std::string inputString = input.front();
  std::vector<std::string> commandbank;

  std::size_t pos = 0;

  while ((pos = inputString.find('[', pos)) != std::string::npos) {
    std::size_t end = inputString.find(']', pos);
    if (end == std::string::npos)
      break;

    // Add the substring directly to the vector
    commandbank.emplace_back(inputString.substr(pos + 1, end - pos - 1));
    pos = end + 1;
  }

  std::set<int> seenNumbers;
  for (const auto &command : commandbank) {
    int firstResponse = handleCommand4Digits(command, 0);
    recursiveDive(commandbank, firstResponse, seenNumbers);
  }

  for (const auto &num : seenNumbers) {
    count += num;
  }
  return std::to_string(count);
}

std::string solve2ArrayCheck(const aoc::Input &input) {
  int count = 0;
  std::string inputString = input.front();
  std::vector<std::string> commandbank;

  std::size_t pos = 0;

  while ((pos = inputString.find('[', pos)) != std::string::npos) {
    std::size_t end = inputString.find(']', pos);
    if (end == std::string::npos)
      break;

    // Add the substring directly to the vector
    commandbank.emplace_back(inputString.substr(pos + 1, end - pos - 1));
    pos = end + 1;
  }

  bool seenNumbers[10000] = {false};
  for (const auto &command : commandbank) {
    int firstResponse = handleCommand4Digits(command, 0);
    recursiveDiveWithArraySeen(commandbank, firstResponse, seenNumbers);
  }

  for (int i = 0; i < 10000; ++i) {
    if (seenNumbers[i]) {
      count += i;
    }
  }
  return std::to_string(count);
}

std::string solve2Queue(const aoc::Input &input) {
  if (input.empty())
    return "0";

  std::string inputString = input.front();
  std::vector<std::string> commandbank;
  std::size_t pos = 0;
  while ((pos = inputString.find('[', pos)) != std::string::npos) {
    const std::size_t end = inputString.find(']', pos);
    if (end == std::string::npos)
      break;
    commandbank.emplace_back(inputString.substr(pos + 1, end - pos - 1));
    pos = end + 1;
  }

  bool seenNumbers[10000] = {false};
  std::queue<int> pending;
  seenNumbers[0] = true;
  pending.push(0);

  int count = 0;
  while (!pending.empty()) {
    const int number = pending.front();
    pending.pop();
    count += number;

    for (const auto &command : commandbank) {
      const int next = handleCommand4Digits(command, number);
      if (!seenNumbers[next]) {
        seenNumbers[next] = true;
        pending.push(next);
      }
    }
  }

  return std::to_string(count);
}

} // namespace day05
