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

struct Program {
  std::string input;
  std::vector<std::string> instr;
  int64_t pc{0}; // position in code
  int64_t r{0};  // the register
};

std::string get_next_instruction(Program &program) {
  std::string ret;
  // End of program
  if (program.input[program.pc] == '\0')
    return ret;

  // Must be start of instruction
  assert(program.input[program.pc] == '[');

  auto end = program.input.find(']', program.pc);
  ret = program.input.substr(program.pc + 1, end - program.pc - 1);
  program.pc = end + 1;

  return ret;
}

void prep(const std::string &input, Program& program) {
  program.input = input;
  while (true) {
    auto instr = get_next_instruction(program);
    if (instr.empty())
      break;
    program.instr.push_back(instr);
  }
}

int64_t calc_all(Program& program){

  for (const auto& instr : program.instr){

    if (instr == "oct")
    {
      std::stringstream ss;
      ss << std::oct << program.r;
      program.r = atoi(ss.str().c_str());
    }
    else if (instr == "bksp")
    {
      program.r /= 10;
    }
    else if (instr.starts_with("*"))
    {
      auto str = instr.c_str()+1;
      auto mult = atoi(str);
      program.r *= mult;
    }
    else if (instr.starts_with("/"))
    {
      auto str = instr.c_str()+1;
      auto mult = atoi(str);
      program.r /= mult;
    }
    else if (instr.contains("->"))
    {
      auto c1 = instr[0];
      auto c2 = instr[3];

      std::stringstream ss;

      ss << program.r;

      auto str = ss.str();

      for (int i=0; i < str.length(); ++i)
      {
        if (str[i] == c1)
        {
          str[i] = c2;
        }
      }
      program.r = atoi(str.c_str());
    }
    else {
      // Finaly, it is a number
      auto n = atoi(instr.c_str());

      program.r *= 10;
      program.r += n;
    }
  }

  return program.r;
}

int64_t calc(const std::string& input, int64_t r = 0)
{
  Program p;
  p.r = r;
  prep(input, p);
  return calc_all(p);
}

int64_t solve_1()
{
  std::vector<std::string> buttons;
  auto line = "[*6] [1->9] [9] [3] [0->4] [oct] [bksp] [/3] [*5]";
  boost::split(buttons,line, boost::is_any_of(" "));

  // Pressing no button is also an option.
  // This will enable us in the loop to have 0,1,2,3 buttons pressed
  buttons.push_back(""); 

  std::vector<std::string> programs;
  for (const auto& x : buttons)
  {
    for (const auto& y : buttons)
    {
      for (const auto& z : buttons)
      {
        auto tmp = x;
        tmp += y;
        tmp += z;
        programs.push_back(tmp);
      }
    }
  }

  std::set<int64_t> numbers; 

  for (const auto& p: programs)
  {
    numbers.insert(calc(p));
  }


  int64_t ret = 0;
  for (auto i : numbers)
  {
    ret += i;
  }
  return ret;
}

using QueueItem = std::pair<int64_t, std::string>;

int64_t solve_2()
{
  std::vector<std::string> buttons;
  auto line = "[*6] [1->9] [9] [3] [0->4] [oct] [bksp] [/3] [*5]";
  boost::split(buttons,line, boost::is_any_of(" "));

  std::vector<std::string> programs;
  std::set<int64_t> numbers;
  std::queue<std::int64_t> queue;

  queue.push({0});

  while (!queue.empty()) {
    auto current = queue.front();
    queue.pop();

    if (numbers.find(current) != numbers.end()) {
      continue;
    }
    numbers.insert(current);

    for (const auto& b : buttons)
    {
      auto res = calc(b, current);
      if (res < 10000)
      {
        queue.push(res);
      }
    }
  }

  int64_t ret = 0;
  for (auto i : numbers)
  {
    ret += i;
  }
  return ret;
}


int main(int argc, char **argv) {
  std::cout << "Start" << std::endl;

  assert(0 == calc(""));
  assert(9 == calc("[9]"));
  assert(4 == calc("[9][/2]"));
  assert(1 == calc("[9][oct][bksp]"));
  assert(2 == calc("[9][/2][/2]"));
  assert(5 == calc("[9][oct][/2]"));
  assert(8 == calc("[9][*9][bksp]"));
  assert(11 == calc("[9][oct]"));
  assert(13 == calc("[9][oct][oct]"));
  assert(36 == calc("[9][/2][*9]"));
  assert(40 == calc("[9][*9][/2]"));
  assert(49 == calc("[9][9][/2]"));
  assert(81 == calc("[9][*9]"));
  assert(89 == calc("[9][*9][1->9]"));
  assert(99 == calc("[9][9]"));
  assert(119 == calc("[9][oct][9]"));
  assert(121 == calc("[9][*9][oct]"));
  assert(143 == calc("[9][9][oct]"));
  assert(729 == calc("[9][*9][*9]"));
  assert(819 == calc("[9][*9][9]"));
  assert(891 == calc("[9][9][*9]"));
  assert(999 == calc("[9][9][9]"));

  auto score = solve_1();
  auto score2 = solve_2();

  std::cout << "Score: " << score << std::endl;
  std::cout << "Score2: " << score2 << std::endl;

  return 0;
}