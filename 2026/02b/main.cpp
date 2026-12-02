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

struct Robot {
  Robot(const std::string &program) {
    m_program = program;

    for (char c : m_program) {
      m_char_count[c].first++;
    }
  }
  std::string m_program;
  std::map<char, std::pair<int64_t, bool>> m_char_count;

  char get_char(int64_t pos) {
    return m_program[pos % m_program.size()];
  }

  bool program_finished(int64_t pos) {
    return pos >= m_program.size();
  }

};

struct Map {
  std::string m_wavepoints{"roygbv"};
  int64_t m_pos{0};

  char getChar() {
    return m_wavepoints[m_pos%m_wavepoints.size()];
  }

  void find_next(char c) {
    m_pos++;
    while (getChar() != c) {
      m_pos++;
    }
  }
  int64_t char_pos(char c) const {
    for (int64_t i = 0; i < m_wavepoints.size(); i++) {
      if (m_wavepoints[i] == c) {
        return i;
      }
    }
    assert(false);
    return -1;
  }

  int64_t distance_chars(char c1, char c2) const {
    int64_t current_pos = char_pos(c1);
    int64_t target_pos = char_pos(c2);
    if (target_pos >= current_pos) {
      return target_pos - current_pos;
    } else {
      return m_wavepoints.size() - current_pos + target_pos;
    }
  }
};

int64_t solve1(const std::string &input) {
  Robot robot(input);
  Map map;
  int64_t program_pos = 0;

  while (!robot.program_finished(program_pos)) {
    // Get the next character in the robot's pattern
    char next_char = robot.get_char(program_pos);

    // Find the distance to next
    map.find_next(next_char);

    // Advance the robot's current pointer to the next character in the pattern
    program_pos++;
  }

  return map.m_pos;
}

std::pair<char, int64_t> find_next_char_with_greatest_distance(const Robot &robot, const Map &map, char current_char) {
  int64_t max_distance = -1;
  char next_char = current_char;

  for (auto [c, used] : robot.m_char_count) {
    if (used.second)
    {
      continue;
    }

    auto distance = map.distance_chars(current_char, c);

    if (distance > max_distance) {
      max_distance = distance;
      next_char = c;
    }
  }

  return {next_char, max_distance};
}

int64_t solve2(const std::string &input) {
  Robot robot(input);
  Map map;
  int64_t program_pos = 0;

  int64_t score = 0;

  char next_char = 'r';

  for (int i = 0; i < robot.m_char_count.size(); i++) {
    auto current_score = robot.m_char_count[next_char].first * map.m_wavepoints.size();
    score += current_score;
    robot.m_char_count[next_char].second = true;

    // Find the next char with greatest distance to next
    auto ret = find_next_char_with_greatest_distance(robot, map, next_char);
    // If the char returned is the same as the current char, we are done
    if (next_char == ret.first) {
      break;
    }
    next_char = ret.first;

    // Add score and remove the next char from the robot's char count
    score += ret.second;
    robot.m_char_count[next_char].first--;
  }

  return score;
}

int main(int argc, char **argv) {
  std::cout << "Start" << std::endl;

  std::ifstream is("basic.input");

  {
    Robot robot("roygbv");
    assert(robot.get_char(0) == 'r');
    assert(robot.get_char(1) == 'o');
    assert(robot.get_char(2) == 'y');
    assert(robot.get_char(3) == 'g');
    assert(robot.get_char(4) == 'b');
    assert(robot.get_char(5) == 'v');
    assert(!robot.program_finished(0));
    assert(!robot.program_finished(1));
    assert(!robot.program_finished(5));
    assert(robot.program_finished(6));
  }

  assert(solve1("obbvb") == 16);
  assert(solve1("roygbv") == 11);
  assert(solve1("vbgyor") == 30);
  assert(solve1("vvvvvv") == 35);
  
  assert(solve2("rybryb") == 32);
  assert(solve2("vrvbvg") == 33);
  assert(solve2("groovyyoyo") == 55);
  assert(solve2("roygbvroygbvroygbv") == 103);

  std::string input;
  while (is) {
    std::getline(is, input);
    break;
    // if (input.empty())
    //   break;
  }

  auto total_moves = solve1(input);
  auto total_moves2 = solve2(input);

  std::cout << "Score 1: " << total_moves << std::endl;
  std::cout << "Score 2: " << total_moves2 << std::endl;



  return 0;
}