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

bool checkPoint(const Map &map, Point p) {
  if (!is_inside(map, p)) {
    return false;
  }
  return map[p.y][p.x] == '#';
}

int64_t find_squares2(const Map &map, Point p, size_t r) {
  int64_t score = 0;

  for (size_t i = 1; i < map.size(); ++i)
  {
    Point p2{p.x + i, p.y + r};
    Point p3{p.x - r, p.y + i};
    Point p4{p3.x + i, p3.y + r};
    if (checkPoint(map, p2) && checkPoint(map, p3) &&
        checkPoint(map, p4)) {
      ++score;
    }
  }

  return score;
}

int64_t solve2(const Map &map) {
  int64_t score = 0;

  for (size_t y = 0; y < map.size(); ++y) {
    for (size_t x = 0; x < map[y].size(); ++x) {
      if (map[y][x] == '#') {
        for (size_t r = 0; r < map.size(); ++r) {
            score += find_squares2(map, {x, y}, r);
        }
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
  auto score2 = solve2(map);

  std::cout << "Score: " << score << std::endl;
  std::cout << "Score: " << score2 << std::endl;

  return 0;
}