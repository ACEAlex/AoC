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
#include <limits>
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

using Inputs = std::vector<std::string>;
static const std::string colors = "roygbv";

int64_t solve1(const std::string &input) {

  for (auto instr_length = 1; instr_length < input.size(); ++instr_length) {
    bool good = true;
    for (int i = 0; i < instr_length; ++i) {
      char c = '?';
      size_t j = i;
      while (j < input.size() && good) {
        // If we find a ?, we can just accept it and continue
        if (input[j] != '?') {
          // If prevous char was ? and we now have a char. Lets lock it in.
          if (c == '?') {
            c = input[j];
          }
          // If we have a char and it is different than the previous char, we have a problem.
          else if (c != input[j]) {
            good = false;
          }
        }
        j += instr_length;
      }

    }
    if (good) {
      return instr_length;
    }
  }
  return input.size();
}

int main(int argc, char **argv) {
  std::cout << "Start" << std::endl;

  Inputs inputs;
  std::string concat_input;

  assert(solve1("rgbrgbrgbr") == 3);
  assert(solve1("?rv") == 2);
  assert(solve1("o??v???y") == 5);
  assert(solve1("??bg?v??") == 4);
  assert(solve1("??b?????") == 1);
  assert(solve1("???") == 1);
  assert(solve1("rro???g?g?????r???????g???yy?v?o???vb?g???y??v?or????r?o????????r??v?r") == 16);


  std::ifstream is("basic.input");
  while (is) {
    std::string input;
    std::getline(is, input);
    if (input.empty())
      break;

    inputs.push_back(input);
    concat_input += input;
  }

  int64_t score = 0;
  
  for (const auto &input : inputs) {
    auto current = solve1(input);
    std::cout << input << " => " << current << std::endl;
    score += current;
  }
  
  int64_t score2 = solve1(concat_input);

  std::cout << "Score: " << score << std::endl;
  std::cout << "Score2: " << score2 << std::endl;

  return 0;
}