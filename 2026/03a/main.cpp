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

using Map = std::vector<std::string>;

struct Point {
  size_t x{0};
  size_t y{0};
};

bool is_inside(const Map &map, Point p) {
  return (p.y < map.size() && p.x < map[p.y].size());
}

int64_t find_squares(const Map &map, Point p) {
  int64_t score = 0;

  Point p1 = p;

  p.x++;
  p.y++;

  while(is_inside(map, p))
  {
    if (map[p.y][p.x] == '#' && map[p1.y][p.x] == '#' && map[p.y][p1.x] == '#') {
      ++score;
    }
    ++p.x;
    ++p.y;
  }

  return score;
}

int64_t solve1(const Map &map) {
  int64_t score = 0;

  for (size_t y = 0; y < map.size(); ++y) {
    for (size_t x = 0; x < map[y].size(); ++x) {
      if (map[y][x] == '#') {
        score += find_squares(map, {x, y});
      }
    }
  }
  return score;
}

int main(int argc, char **argv) {
  std::cout << "Start" << std::endl;

  Map map;

  std::ifstream is("basic.input");
  while (is) {
    std::string input;
    std::getline(is, input);
    if (input.empty())
      break;

    map.push_back(input);
  }

  auto score = solve1(map);

  std::cout << "Score: " << score << std::endl;

  return 0;
}