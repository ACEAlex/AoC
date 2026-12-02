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
  }
  std::string m_program;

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
    assert(!robot.program_finished(2));
    assert(!robot.program_finished(3));
    assert(!robot.program_finished(4));
    assert(!robot.program_finished(5));
    assert(robot.program_finished(6));
  }

  assert(solve1("obbvb") == 16);
  assert(solve1("roygbv") == 11);
  assert(solve1("vbgyor") == 30);
  assert(solve1("vvvvvv") == 35);

  std::string input;
  while (is) {
    std::getline(is, input);
    break;
    // if (input.empty())
    //   break;
  }

  auto total_moves = solve1(input);

  std::cout << "Score: " << total_moves << std::endl;

  return 0;
}