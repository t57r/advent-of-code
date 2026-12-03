#include <algorithm>
#include <cassert>
#include <fstream>
#include <iostream>
#include <map>
#include <ranges>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

std::vector<int> readInput(const std::string filename) {
  std::ifstream file{filename};

  if (!file.is_open()) {
    throw std::runtime_error{"Cannot open file: " + filename};
  }

  std::vector<int> numbers;
  int number;

  while (file >> number) {
    numbers.push_back(number);
  }

  return numbers;
}

std::map<int, int> numbersFrequencies(const std::vector<int> &numbers) {
  std::map<int, int> res{};
  for (auto n : numbers) {
    res[n]++;
  }
  return res;
}

template <typename Compare>
std::vector<int> three(const std::map<int, int> &frequencies, Compare compare) {
  using Entry = std::pair<int, int>;

  std::vector<Entry> entries{frequencies.begin(), frequencies.end()};
  std::ranges::sort(entries, compare, &Entry::second);

  return entries | std::ranges::views::take(3) | std::views::keys |
         std::ranges::to<std::vector<int>>();
}

long productOfVector(const std::vector<int> &numbers) {
  long p = 1;
  for (auto n : numbers) {
    p *= n;
  }
  return p;
}

int main() {
  auto numbers = readInput("input.txt");
  auto frequencies = numbersFrequencies(numbers);
  auto topThreeNumbers = three(frequencies, std::greater{});
  for (auto n : topThreeNumbers) {
    std::cout << " - " << n << "\n";
  }
  std::cout << "Part1 Product of the most common three: "
            << productOfVector(topThreeNumbers) << "\n";

  auto leastThreeNumbers = three(frequencies, std::less{});
  for (auto n : leastThreeNumbers) {
    std::cout << " - " << n << "\n";
  }
  std::cout << "Part2 Product of the least common three: "
            << productOfVector(leastThreeNumbers) << "\n";
}
