#include "../shared/Constants.hpp"
#include "../shared/PairHash.hpp"
#include "../shared/ScopedTimer.hpp"
#include <climits>
#include <fstream>
#include <queue>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <variant>
#include <vector>

using CharMatrix = std::vector<std::string>;
using CharMatrixMap = std::unordered_map<char, CharMatrix>;

using Position = std::pair<int, int>;
using EndCostMap = std::unordered_map<Position, long, IntPairHash>;
using StartEndMap = std::unordered_map<Position, EndCostMap, IntPairHash>;
using RoomKey = std::pair<char, int>;
using RoomCostMap = std::unordered_map<RoomKey, StartEndMap, IntPairHash>;

using PositionSet = std::unordered_set<Position, IntPairHash>;

using ScoreMap = std::unordered_map<Position, long, IntPairHash>;
using PairScoreMap = std::unordered_map<Position, ScoreMap, IntPairHash>;

using PositionHeapPair = std::pair<long, Position>;
using PairPositionHeapPair = std::pair<long, std::pair<Position, Position>>;
using PositionHeapElement =
    std::variant<PairPositionHeapPair, PositionHeapPair>;

struct {
  bool operator()(const PositionHeapElement &l,
                  const PositionHeapElement &r) const {
    auto getScore = [](const auto &elem) { return elem.first; };
    return std::visit(getScore, l) > std::visit(getScore, r);
  }
} scoreGreater;
using PositionHeap =
    std::priority_queue<PositionHeapPair, std::vector<PositionHeapPair>,
                        decltype(scoreGreater)>;
using PairPositionHeap =
    std::priority_queue<PairPositionHeapPair, std::vector<PairPositionHeapPair>,
                        decltype(scoreGreater)>;

CharMatrix read_char_matrix(std::ifstream &file_stream, std::string &line) {
  CharMatrix output_matrix;
  while (!line.empty()) {
    output_matrix.push_back(line);
    std::getline(file_stream, line);
  }

  return output_matrix;
}

void read_input_file(std::ifstream &file_stream, std::vector<char> &keys,
                     CharMatrixMap &mundane_rooms,
                     CharMatrixMap &recursive_rooms) {
  std::string line;
  int mode = 0;
  char key;
  while (std::getline(file_stream, line)) {
    switch (mode) {
    case 0:
      key = line[6];
      keys.push_back(key);
      std::getline(file_stream, line);
      mode = 1;
      break;
    case 1:
      recursive_rooms.insert({key, read_char_matrix(file_stream, line)});
      mode = 2;
      break;
    case 2:
      mundane_rooms.insert({key, read_char_matrix(file_stream, line)});
      mode = 3;
      break;
    case 3:
    default:
      mode = 0;
      break;
    }
  }
}

void print_rooms(const CharMatrixMap &mundane_rooms,
                 const CharMatrixMap &recursive_rooms) {
  std::cout << "Rooms" << std::endl;
  std::cout << std::endl;
  for (const auto &[k, v] : mundane_rooms) {
    std::cout << "Key: " << k << std::endl;
    std::cout << "------" << std::endl;
    for (int i = 0; i < v.size(); i++) {
      std::cout << v[i] << " " << recursive_rooms.at(k)[i] << std::endl;
    }
    std::cout << std::endl;
  }
  std::cout << std::endl;
}

void set_position_vectors(int room_size,
                          std::vector<Position> &mundane_edge_positions,
                          std::vector<Position> &edge_positions,
                          std::vector<Position> &directions) {
  int midpoint = room_size / 2;
  mundane_edge_positions = {{midpoint, 0},
                            {0, midpoint},
                            {room_size - 1, midpoint},
                            {midpoint, room_size - 1}};

  for (int i = 1; i < room_size - 1; i++) {
    edge_positions.push_back({0, i});
    edge_positions.push_back({room_size - 1, i});
    edge_positions.push_back({i, 0});
    edge_positions.push_back({i, room_size - 1});
  }
  edge_positions.push_back({0, 0});
  edge_positions.push_back({room_size - 1, 0});
  edge_positions.push_back({0, room_size - 1});
  edge_positions.push_back({room_size - 1, room_size - 1});

  directions = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
}

void print_room_cost_map(const RoomCostMap &room_costs,
                         const std::vector<char> &keys, int max_depth) {
  for (int i = 0; i <= max_depth; i++) {
    std::cout << "Depth: " << i << std::endl;
    std::cout << std::endl;
    for (const auto key : keys) {
      std::cout << "Key: " << key << std::endl;
      std::cout << "------" << std::endl;
      RoomKey room_key = {key, i};
      if (!room_costs.contains(room_key)) {
        std::cout << "EMPTY" << std::endl;
        continue;
      }
      for (const auto &[start_pos, ends] : room_costs.at(room_key)) {
        std::cout << "Start: (" << start_pos.first << ", " << start_pos.second
                  << ")" << std::endl;
        for (const auto &[end_pos, dist] : ends) {
          std::cout << "End: (" << end_pos.first << ", " << end_pos.second
                    << ")";
          std::cout << ", Distance: " << dist << std::endl;
        }
        std::cout << std::endl;
      }
      std::cout << std::endl;
    }
    std::cout << std::endl;
  }
}

void print_result(int room_size, char target, int max_recursion_depth,
                  const RoomCostMap &room_costs) {
  std::priority_queue<long, std::vector<long>, std::greater<long>> result_heap;
  for (const auto &[start_pos, end_pos_map] :
       room_costs.at({target, max_recursion_depth})) {
    if (start_pos.second == 0) {
      for (const auto &[end_pos, cost] : end_pos_map) {
        if (end_pos.second == room_size - 1) {
          result_heap.push(cost);
        }
      }
    }
  }

  std::cout << result_heap.top() << std::endl;
}

long djikstra_mundane(const Position &start, const Position &end,
                      const CharMatrix &mundane_room, int size,
                      const std::vector<Position> &directions) {
  PositionHeap score_heap;
  ScoreMap score_map;

  score_heap.push({0, start});
  score_map.insert({start, 0});

  while (!score_heap.empty()) {
    auto [score, pos] = score_heap.top();
    score_heap.pop();
    if (score > score_map[pos] + 0) {
      continue;
    }

    if ((pos.first == end.first) and (pos.second == end.second)) {
      return score_map[end];
    }

    for (const auto &[dr, dc] : directions) {
      int mr = pos.first + dr;
      int mc = pos.second + dc;
      if ((mr == -1) or (mr == size) or (mc == -1) or (mc == size)) {
        continue;
      }
      if (mundane_room[mr][mc] != '#') {
        Position new_pos = {mr, mc};
        long new_score = score + 1;
        long map_score =
            score_map.contains(new_pos) ? score_map[new_pos] : LONG_MAX;
        if (new_score < map_score) {
          score_map[new_pos] = new_score;
          score_heap.push({new_score, new_pos});
        }
      }
    }
  }

  return LONG_MAX;
}

StartEndMap parse_mundane_room(const CharMatrix &mundane_room, int size,
                               std::vector<Position> &edge_positions,
                               const std::vector<Position> &directions) {
  StartEndMap mundane_map;
  int edge_count = edge_positions.size();
  for (int i = 0; i < edge_count - 1; i++) {
    for (int j = i + 1; j < edge_count; j++) {
      long travel_cost = djikstra_mundane(edge_positions[i], edge_positions[j],
                                          mundane_room, size, directions);
      if (travel_cost == LONG_MAX) {
        continue;
      }
      long map_score =
          mundane_map.contains(edge_positions[i])
              ? mundane_map.at(edge_positions[i]).contains(edge_positions[j])
                    ? mundane_map.at(edge_positions[i]).at(edge_positions[j])
                    : LONG_MAX
              : LONG_MAX;
      if (travel_cost < map_score) {
        mundane_map[edge_positions[i]][edge_positions[j]] = travel_cost;
        mundane_map[edge_positions[j]][edge_positions[i]] = travel_cost;
      }
    }
  }

  return mundane_map;
}

void djikstra_recursive(const Position &start_current,
                        const Position &start_lower,
                        const PositionSet &end_positions,
                        const CharMatrix &recursive_room,
                        RoomCostMap &room_costs, char key_char,
                        int current_depth, int size) {
  PairPositionHeap score_heap;
  PairScoreMap score_map;

  score_heap.push({0, {start_current, start_lower}});
  score_map.insert({start_current, {}});
  score_map.at(start_current).insert({start_lower, 0});

  while (!score_heap.empty()) {
    auto [score, pos] = score_heap.top();
    auto [pos_current, pos_lower] = pos;
    score_heap.pop();
    char input_key = recursive_room[pos_current.first][pos_current.second];
    long input_score = score_map.contains(pos_current)
                           ? score_map.at(pos_current).contains(pos_lower)
                                 ? score_map.at(pos_current).at(pos_lower)
                                 : LONG_MAX
                           : LONG_MAX;
    if (score > input_score) {
      continue;
    }
    if (!room_costs[{input_key, current_depth - 1}].contains(pos_lower)) {
      continue;
    }

    if (end_positions.contains(pos_current)) {
      for (const auto &[end_lower, cost_lower] :
           room_costs.at({input_key, current_depth - 1}).at(pos_lower)) {
        auto [r, c] = pos_current;
        auto [lr, lc] = end_lower;
        if (((lr == 0) and (r == 0)) or
            ((lr == size - 1) and (r == size - 1)) or
            ((lc == 0) and (c == 0)) or
            ((lc == size - 1) and (c == size - 1))) {
          long travel_cost = score_map[pos_current][pos_lower] + cost_lower;
          StartEndMap &recursive_map = room_costs[{key_char, current_depth}];
          long map_score =
              recursive_map.contains(start_current)
                  ? recursive_map.at(start_current).contains(pos_current)
                        ? recursive_map.at(start_current).at(pos_current)
                        : LONG_MAX
                  : LONG_MAX;
          if (travel_cost < map_score) {
            recursive_map[start_current][pos_current] = travel_cost;
            recursive_map[pos_current][start_current] = travel_cost;
          }
        }
      }
    }

    for (const auto &[end_lower, cost_lower] :
         room_costs.at({input_key, current_depth - 1}).at(pos_lower)) {
      auto [r, c] = pos_current;
      auto [lr, lc] = end_lower;
      if ((lr == 0) and (r != 0)) {
        Position new_current = {r - 1, c};
        Position end_mirror = {size - 1, lc};
        long new_score = score + cost_lower + 1;
        long map_score = score_map.contains(new_current)
                             ? score_map.at(new_current).contains(end_mirror)
                                   ? score_map.at(new_current).at(end_mirror)
                                   : LONG_MAX
                             : LONG_MAX;
        if (new_score < map_score) {
          score_map[new_current][end_mirror] = new_score;
          score_heap.push({new_score, {new_current, end_mirror}});
        }
      }
      if ((lr == size - 1) and (r != size - 1)) {
        Position new_current = {r + 1, c};
        Position end_mirror = {0, lc};
        long new_score = score + cost_lower + 1;
        long map_score = score_map.contains(new_current)
                             ? score_map.at(new_current).contains(end_mirror)
                                   ? score_map.at(new_current).at(end_mirror)
                                   : LONG_MAX
                             : LONG_MAX;
        if (new_score < map_score) {
          score_map[new_current][end_mirror] = new_score;
          score_heap.push({new_score, {new_current, end_mirror}});
        }
      }
      if ((lc == 0) and (c != 0)) {
        Position new_current = {r, c - 1};
        Position end_mirror = {lr, size - 1};
        long new_score = score + cost_lower + 1;
        long map_score = score_map.contains(new_current)
                             ? score_map.at(new_current).contains(end_mirror)
                                   ? score_map.at(new_current).at(end_mirror)
                                   : LONG_MAX
                             : LONG_MAX;
        if (new_score < map_score) {
          score_map[new_current][end_mirror] = new_score;
          score_heap.push({new_score, {new_current, end_mirror}});
        }
      }
      if ((lc == size - 1) and (c != size - 1)) {
        Position new_current = {r, c + 1};
        Position end_mirror = {lr, 0};
        long new_score = score + cost_lower + 1;
        long map_score = score_map.contains(new_current)
                             ? score_map.at(new_current).contains(end_mirror)
                                   ? score_map.at(new_current).at(end_mirror)
                                   : LONG_MAX
                             : LONG_MAX;
        if (new_score < map_score) {
          score_map[new_current][end_mirror] = new_score;
          score_heap.push({new_score, {new_current, end_mirror}});
        }
      }
    }
  }

  return;
}

void parse_recursive_room(char key_char, const CharMatrix &recursive_room,
                          const std::vector<Position> &edge_positions,
                          RoomCostMap &room_costs, int current_depth,
                          int size) {
  std::vector<std::pair<Position, Position>> start_pairs;
  PositionSet end_positions;

  for (const auto &[r, c] : edge_positions) {
    if (c == 0) {
      char key = recursive_room[r][c];
      if (room_costs.contains({key, current_depth - 1})) {
        for (const auto &[lower_key, _] :
             room_costs.at({key, current_depth - 1})) {
          if (lower_key.second == 0) {
            start_pairs.push_back({{r, c}, lower_key});
          }
        }
      }
    } else {
      end_positions.insert({r, c});
    }
  }

  for (const auto &[start_current, start_lower] : start_pairs) {
    djikstra_recursive(start_current, start_lower, end_positions,
                       recursive_room, room_costs, key_char, current_depth,
                       size);
  }
  start_pairs.clear();
  end_positions.clear();

  for (const auto &[r, c] : edge_positions) {
    if (c == size - 1) {
      char key = recursive_room[r][c];
      if (room_costs.contains({key, current_depth - 1})) {
        for (const auto &[lower_key, _] :
             room_costs.at({key, current_depth - 1})) {
          if (lower_key.second == size - 1) {
            start_pairs.push_back({{r, c}, lower_key});
          }
        }
      }
    } else {
      end_positions.insert({r, c});
    }
  }

  for (const auto &[start_current, start_lower] : start_pairs) {
    djikstra_recursive(start_current, start_lower, end_positions,
                       recursive_room, room_costs, key_char, current_depth,
                       size);
  }
  start_pairs.clear();
  end_positions.clear();

  for (const auto &[r, c] : edge_positions) {
    if (r == 0) {
      char key = recursive_room[r][c];
      if (room_costs.contains({key, current_depth - 1})) {
        for (const auto &[lower_key, _] :
             room_costs.at({key, current_depth - 1})) {
          if (lower_key.first == 0) {
            start_pairs.push_back({{r, c}, lower_key});
          }
        }
      }
    } else {
      end_positions.insert({r, c});
    }
  }

  for (const auto &[start_current, start_lower] : start_pairs) {
    djikstra_recursive(start_current, start_lower, end_positions,
                       recursive_room, room_costs, key_char, current_depth,
                       size);
  }
  start_pairs.clear();
  end_positions.clear();

  for (const auto &[r, c] : edge_positions) {
    if (r == size - 1) {
      char key = recursive_room[r][c];
      if (room_costs.contains({key, current_depth - 1})) {
        for (const auto &[lower_key, _] :
             room_costs.at({key, current_depth - 1})) {
          if (lower_key.first == size - 1) {
            start_pairs.push_back({{r, c}, lower_key});
          }
        }
      }
    } else {
      end_positions.insert({r, c});
    }
  }

  for (const auto &[start_current, start_lower] : start_pairs) {
    djikstra_recursive(start_current, start_lower, end_positions,
                       recursive_room, room_costs, key_char, current_depth,
                       size);
  }
  start_pairs.clear();
  end_positions.clear();

  return;
}

int main() {
  ScopedTimer timer;

  char target = 'T';

  std::ifstream file_stream(Constants::input_file_name);
  if (!file_stream.is_open()) {
    std::cerr << Constants::file_open_error << std::endl;
    return 1;
  }

  std::vector<char> keys;
  CharMatrixMap mundane_rooms;
  CharMatrixMap recursive_rooms;
  read_input_file(file_stream, keys, mundane_rooms, recursive_rooms);

  // print_rooms(mundane_rooms, recursive_rooms);

  int room_size = mundane_rooms[target].size();
  std::vector<Position> mundane_edge_positions;
  std::vector<Position> edge_positions;
  std::vector<Position> directions;
  set_position_vectors(room_size, mundane_edge_positions, edge_positions,
                       directions);

  int max_recursion_depth = 9;
  int recursion_depth = 1;
  RoomCostMap room_costs;

  for (const auto &[key_char, room] : mundane_rooms) {
    room_costs.insert({{key_char, 0},
                       parse_mundane_room(room, room_size,
                                          mundane_edge_positions, directions)});
  }
  while (recursion_depth <= max_recursion_depth) {
    for (const auto &[key_char, room] : recursive_rooms) {
      parse_recursive_room(key_char, room, edge_positions, room_costs,
                           recursion_depth, room_size);
    }
    recursion_depth++;
  }

  // print_room_cost_map(room_costs, keys, max_recursion_depth);

  print_result(room_size, target, max_recursion_depth, room_costs);

  return 0;
}
