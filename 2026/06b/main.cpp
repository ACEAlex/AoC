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

using LightId = int64_t;

struct Light
{
  LightId m_id;
  std::vector<LightId> m_raw_connections;
  std::map<LightId,Light*> m_connections;

  // largest distance to any node
  size_t m_e{0};
};

using Lights = std::map<LightId, Light>;

Light parse_light(const std::string& input)
{
  Light light;
  std::vector<std::string> v;
  boost::split(v, input, boost::is_any_of("-"));

  assert(v.size() == 2);
  light.m_id = atoi(v[0].c_str());

  std::vector<std::string> v2;
  boost::split(v2, v[1], boost::is_any_of(","));

  for (const auto& s : v2)
  {
    light.m_raw_connections.push_back(atoi(s.c_str()));
  }

  return light;
}

void init_graph(Lights& lights)
{
  // Connect all lights
  for (auto& [id,l] : lights)
  {
    for (const auto& c : l.m_raw_connections)
    {
      auto& target = lights[c];
      target.m_id = c; // Make sure newly created light have id assigned

      // Connect one way
      lights[l.m_id].m_connections.insert({c, &target });

      // Connect other way
      target.m_connections.insert({l.m_id, &l});
    }
  }
}

struct QueueItem {
  LightId pos;
  size_t distance;
  
  bool operator<(const QueueItem &other) const {
    // < = largest first
    return distance > other.distance;
  }
};


using Distances = std::map<std::pair<LightId, LightId>, int64_t>;

int64_t calc_distance(const Lights& lights, const Light& l1, const Light& target, Distances& dist)
{
  std::priority_queue<QueueItem> queue;
  std::set<LightId> visited;
  queue.push({l1.m_id, 0});

  while (!queue.empty()) {
    auto current = queue.top();
    queue.pop();

    if (visited.find(current.pos) != visited.end()) {
      continue;
    }
    visited.insert(current.pos);

    // Register in global distance cache if not already there
    dist[{l1.m_id, current.pos}] = current.distance;
    dist[{current.pos, l1.m_id }] = current.distance;
  
    if (current.pos == target.m_id) {
      // std::cout << "d(" << l1.m_id << "," << target.m_id << ") = " << current.distance << std::endl;
      return current.distance;
    }

    // Try walking all the connections from here
    for (const auto& [light_id, light] : lights.at(current.pos).m_connections){
      queue.push({light_id, current.distance+1});
    }
  }

  assert(false);
  return 0;
}

LightId solve_1(Lights& lights)
{
  // The smalles distance between two node
  Distances dist;
  for (auto& [l1_id, l1] : lights)
  {
    std::cout << "Light: " << l1_id << std::endl;
    for (const auto& [l2_id, l2] : lights)
    {
      // Don't calculate distance to own
      if (l1.m_id == l2.m_id)
        continue;

      auto it = dist.find({l1.m_id, l2.m_id});
      if (it != dist.end())
      {
        if (it->second > l1.m_e)
          l1.m_e = it->second;
        continue;
      }
      
      auto d = calc_distance(lights, l1, l2, dist);
      
      dist[{l1.m_id, l2.m_id}] = d;
      if (d > l1.m_e)
        l1.m_e = d;
    }
  }

  // Find the node with smalles e
  int64_t smallest = std::numeric_limits<int64_t>::max();
  LightId ret;

  for (const auto& l : lights)
  {
    if (l.second.m_e != 0 && l.second.m_e < smallest)
    {
      smallest = l.second.m_e;
      ret = l.first;
      std::cout << "Found new smallest e: " << l.first << std::endl;
    }
  }

  std::cout << "Distance 1 -> 2026: " << dist.at({1, 2026}) << std::endl;
  std::cout << "Distance 2 -> 2026: " << dist.at({2, 2026}) << std::endl;
  std::cout << "Distance 3 -> 2026: " << dist.at({3, 2026}) << std::endl;

  std::cout << "Distance 1 -> 2: " << dist.at({1, 2}) << std::endl;
  std::cout << "Distance 1 -> 3: " << dist.at({1, 3}) << std::endl;
  std::cout << "Distance 2 -> 3: " << dist.at({2, 3}) << std::endl;

  return ret;
}

using XY = std::pair<int,int>;

void solve_2()
{
  XY c1{47,30};
  int dist_c1 = 38;
  XY c2{29,59};
  int dist_c2 = 9;
  XY c3{56,35};
  int dist_c3 = 42;
  
  std::vector<std::string> map(60,{"............................................................................................................."});
  map[c1.second][c1.first] = '1';
  map[c2.second][c2.first] = '2';
  map[c3.second][c3.first] = '3';

  for (int a = 0; a <= dist_c1; ++a)
  {
    XY xy1;
    xy1.first = c1.first - (dist_c1-a);
    xy1.second = c1.second + a; // Furthers up
    
    for (int b = 0; b <= dist_c2; b++)
    {
      XY xy2;
      xy2.first = c2.first + (dist_c2-b);
      xy2.second = c2.second - b; // Furthers down
      for (int c = 0; c <= dist_c3; c++)
      {
        XY xy3;
        xy3.first = c3.first - (dist_c3-c); // Furthers right
        xy3.second = c3.second + c;
        if (xy1 == xy2 && xy2 == xy3)
        {
          std::cout << "The coordinates are " << xy1.first << "," << xy2.second << std::endl;
          map[xy1.second][xy1.first] = 'X';
          // exit(0);
        }
      }
    }
  }
  map[57][36] = '#'; // Suggested
  for (const auto& m : map)
  {
    std::cout << m << std::endl;

  }

}

int main(int argc, char **argv) {
  std::cout << "Start" << std::endl;

  {
    Light light = parse_light("5-7,6,2");
    assert(light.m_id == 5);
    assert(light.m_raw_connections.size() == 3);
    assert(light.m_raw_connections[0] == 7);
    assert(light.m_raw_connections[1] == 6);
    assert(light.m_raw_connections[2] == 2);
  }

  Lights lights;

  std::ifstream is("basic.input");
  while (is) {
    std::string input;
    std::getline(is, input);
    if (input.empty())
      break;

    auto l = parse_light(input);
    auto [it, success] = lights.insert({l.m_id, l});
    assert(success);
  }

  init_graph(lights);

  // auto score = solve_1(lights);
  solve_2();

  // std::cout << "Score: " << score << std::endl;

  return 0;
}