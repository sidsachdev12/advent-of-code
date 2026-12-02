#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <utility>

const std::unordered_map<char, int> letter_to_index = {
    {'r', 0},
    {'o', 1},
    {'y', 2},
    {'g', 3},
    {'b', 4},
    {'v', 5}};

const std::unordered_map<char, int> index_to_letter = {
    {0, 'r'},
    {1, 'o'},
    {2, 'y'},
    {3, 'g'},
    {4, 'b'},
    {5, 'v'}};

int get_distance(std::string waypoints)
{
  int total_distance = 0;

  int curr = 0;

  for (char next : waypoints)
  {
    int next_index = letter_to_index.at(next);

    if (next_index > curr)
    {
      total_distance += next_index - curr;
    }
    else
    {
      total_distance += (6 - curr) + next_index;
    }
    curr = next_index;
  }
  return total_distance;
}

std::pair<char, int> get_furthest_point(char curr, std::unordered_map<char, int> &counter)
{
  if (counter.contains(curr))
  {
    char next = curr;
    int count = counter.at(curr);
    counter.erase(curr);
    return {next, count};
  }

  for (int i = 5; i >= 0; i--)
  {
    char potential_letter = index_to_letter.at(i);
    if (counter.contains(potential_letter))
    {
      char next = potential_letter;
      int count = counter.at(potential_letter);
      counter.erase(potential_letter);
      return {next, count};
    }
  }
}

std::string get_longest_path(std::string waypoints)
{
  char curr = 'r';

  std::unordered_map<char, int> counter;

  std::string longest_path = "";

  for (char points : waypoints)
  {
    counter[points]++;
  }

  while (!counter.empty())
  {
    auto [next, freq] = get_furthest_point(curr, counter);
    std::string next_string(freq, next);
    longest_path += next_string;
    curr = next;
  }

  return longest_path;
}

int main()
{
  // const std::vector<std::string> TESTFILES = {"example1.txt"};
  const std::vector<std::string> TESTFILES = {"example1.txt", "example2.txt", "example3.txt", "example4.txt", "input.txt"};

  for (const auto &file_name : TESTFILES)
  {
    std::ifstream input(file_name);

    if (!input)
    {
      std::cerr << "Could not open file\n";
      return -1;
    }

    std::string waypoints;
    input >> waypoints;
    std::string longest_string = get_longest_path(waypoints);
    std::cout << "The longest path for " << file_name << " is " << longest_string << '\n';
    int res = get_distance(longest_string);
    std::cout << "The distance for " << file_name << " = " << res << '\n';
  }
}