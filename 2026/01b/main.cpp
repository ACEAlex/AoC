#include <algorithm>
#include <bitset>
#include <boost/algorithm/string.hpp>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <list>
#include <map>
#include <memory>
#include <numeric>
#include <ostream>
#include <queue>
#include <set>
#include <sstream>
#include <stack>
#include <string.h>
#include <string>
#include <utility>
#include <vector>


int main(int argc, char **argv) {
  std::cout << "Start" << std::endl;

  std::map<std::int64_t, std::int64_t> items;

  std::ifstream is("basic.input");
  while (is) {
    std::string input;
    std::getline(is, input);
    if (input.empty())
      break;

    auto i = atoi(input.c_str());
    ++items[i];
  }

  std::vector<std::map<std::int64_t, std::int64_t>::iterator> sorted_items;
  for (auto it = items.begin(); it != items.end(); ++it) {
    sorted_items.push_back(it);
  }
  std::sort(sorted_items.begin(), sorted_items.end(),[](const auto &a, const auto &b) {
    return a->second < b->second;
  });

  auto it = sorted_items[0];

  for (const auto &item : sorted_items) {
    std::cout << "Item " << item->first << " Score " << item->second << std::endl;
  }

  auto score = sorted_items[0]->first * sorted_items[1]->first *
               sorted_items[2]->first;

  std::cout << "Score: " << score << std::endl;

  return 0;
}