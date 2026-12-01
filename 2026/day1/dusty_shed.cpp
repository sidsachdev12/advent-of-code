#include <iostream>
#include <vector>
#include <fstream>
#include <unordered_map>
#include <queue>
#include <tuple>
// #include <functional>

std::unordered_map<int, int> get_count(std::vector<int> numbers)
{
  std::unordered_map<int, int> counts;

  for (int i = 0; i < numbers.size(); i++)
  {
    counts[numbers[i]]++;
  }

  return counts;
}

long product_common_ids(std::unordered_map<int, int> counts)
{

  std::priority_queue<std::tuple<int, int>> max_heap;

  for (const auto &[num, freq] : counts)
  {
    max_heap.push({freq, num});
  }

  int prod = 1;

  for (int i = 0; i < 3 && !max_heap.empty(); i++)
  {
    auto [_, num] = max_heap.top();
    prod *= num;
    max_heap.pop();
  }

  return prod;
}

long product_lesser_ids(std::unordered_map<int, int> counts)
{
  std::priority_queue<std::tuple<int, int>, std::vector<std::tuple<int, int>>, std::greater<>> min_heap;

  for (const auto &[num, freq] : counts)
  {
    min_heap.push({freq, num});
  }

  int prod = 1;

  for (int i = 0; i < 3 && !min_heap.empty(); i++)
  {
    auto [_, num] = min_heap.top();
    prod *= num;
    min_heap.pop();
  }

  return prod;
}

int main()
{
  const std::vector<std::string> TESTFILES = {"example.txt", "input.txt"};

  for (const auto &file_name : TESTFILES)
  {

    std::ifstream input(file_name);

    if (!input)
    {
      std::cerr << "Could not open file\n";
      return -1;
    }

    std::vector<int> numbers;
    int num;

    while (input >> num)
    {
      numbers.push_back(num);
    }

    auto counts = get_count(numbers);

    long common_items = product_common_ids(counts);
    long less_items = product_lesser_ids(counts);

    std::cout << file_name << " common => " << common_items << '\n';
    std::cout << file_name << " lesser => " << less_items << '\n';
  }

  return 0;
}