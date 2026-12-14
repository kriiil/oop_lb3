#ifndef SAVE_DATA_H
#define SAVE_DATA_H

#include <string>
#include <vector>

struct StatusData {
  std::string name;
  int value = 0;
  int damage = 0;
};

struct CellData {
  int x = 0;
  int y = 0;
  bool good_for_step = true;
  bool explored = false;
  int factory_part = -1;
  std::vector<StatusData> statuses;
};

struct PlayerData {
  int health = 0;
  int max_health = 0;
  int attack = 0;
  int energy = 0;
  int max_energy = 0;
  int quantity_for_next_rank = 100;
  int rank = 1;
  int experience = 0;
  int x = 0;
  int y = 0;
  int speed = 0;
  int max_speed = 0;
  int vision_distance = 0;
  std::vector<size_t> ability_indices;
  std::vector<StatusData> statuses;
};

struct AiRobotData {
  int health = 0;
  int max_health = 0;
  int attack = 0;
  int energy = 0;
  int max_energy = 0;
  int x = 0;
  int y = 0;
  int speed = 0;
  int max_speed = 0;
  int vision_distance = 0;
  std::string ability = "NONE";
  std::vector<StatusData> statuses;
};

struct FactoryData {
  int x = 0;
  int y = 0;
  int interval_spawn = 1;
  int turns_until_spawn = 0;
  int template_health = 0;
  int template_max_health = 0;
  int template_attack = 0;
  int template_energy = 0;
  int template_max_energy = 0;
  int template_exp_next = 100;
  int template_speed = 0;
  int template_max_speed = 0;
  int template_vision = 0;
};

struct GameSaveData {
  std::string mode;
  int level = 1;
  int field_length = 4;
  int field_height = 4;
  int render_mode = 0;
  std::vector<CellData> cells;
  std::vector<int> ability_upgrades;
  PlayerData player;
  std::vector<AiRobotData> enemies;
  std::vector<AiRobotData> friends;
  std::vector<FactoryData> factories;
};

#endif  