#ifndef GAME_H
#define GAME_H

#include <random>
#include <vector>

#include "ability.h"
#include "game_cycle.h"
#include "heal.h"
#include "input_system.h"
#include "long_range_strike.h"
#include "playing_field.h"
#include "robot.h"
#include "robot_factory.h"
#include "strike_around_one.h"
#include "teleportation.h"
#include "burn_status.h"
#include "overload_status.h"
#include "save_data.h"
#include "shield_status.h"
#include "slowdown_status.h"
#include "status.h"

template <typename LevelGeneration>
class Game {
 public:
  bool InitializationLevel();
  bool TransitionToNextLevel();
  bool ActionInLevel(Command cmd, bool& leveled_up);
  bool UsePlayerAbility(size_t ability_index, int x, int y,
                        bool& level_up);
  GameSaveData ExportState(const std::string& mode_name) const;
  bool ImportState(const GameSaveData& data);

  bool IsPlayerAlive() const { return playing_robot_.GetHealth() > 0; }
  bool IsLevelComplited() const {
    return game_cycle_.NumberOfLiveEnemies() == 0;
  }
  const PlayingField& GetField() const { return board_game_; }
  const Robot& GetPlayer() const { return playing_robot_; }
  const GameCycle& GetGameCycle() const { return game_cycle_; }
  int GetCurrentLevel() const { return count_level_; }

  size_t GetAbilitiesPoolSize() const { return all_player_abilities_.size(); }
  void ChooseInitialPlayerAbility(size_t index) {
    game_cycle_.ChooseInitialPlayerAbility(index);
  }
  void ApplyRankStats(int health, int attack, int energy) {
    game_cycle_.ApplyRankStats(health, attack, energy);
  }
  std::vector<IAbility*> GetUnlearnedAbilities() const {
    return game_cycle_.GetUnlearnedAbilities();
  }
  void LearnNewAbility(IAbility* ability) {
    game_cycle_.LearnNewAbility(ability);
  }
  void UpgradePlayerAbility(size_t index) {
    game_cycle_.UpgradePlayerAbility(index);
  }

 private:
  void PreparingForNextLevel();
  void AssemblyNewLevel();
  void AssignEnemyAbilities();
  void CheckKillsAndExperience(int enemies_before, bool& leveled_up);
  std::vector<StatusData> ExportStatuses(
  const std::vector<IStatus*>& statuses) const;
  AiRobotData ExportAiRobot(const Robot* robot) const;
  IStatus* CreateStatusFromData(const StatusData& data) const;

  LevelGeneration level_generation_;
  int count_level_ = 1;

  PlayingField board_game_{4, 4};
  Robot playing_robot_{100, 100, 15, 100, 100, 100, true, false, 3, 3, 2};
  std::vector<Robot*> enemies_;
  std::vector<Robot> enemies_storage_;
  std::vector<Robot*> friends_;
  std::vector<Robot> friends_storage_;
  std::vector<RobotFactory> factories_;

  StrikeAroundOne player_strike_around_{20, 30, 1};
  LongRangeStrike player_long_strike_{25, 25, 5};
  HealAbility player_heal_{30, 20, 10};
  TeleportationAbility player_teleport_{35, 5};

  std::vector<IAbility*> all_player_abilities_{
      &player_strike_around_,
      &player_long_strike_,
      &player_heal_,
      &player_teleport_};

  GameCycle game_cycle_{board_game_, &playing_robot_, enemies_, friends_,
                        all_player_abilities_};

  HealAbility enemy_heal_{20, 15, 5};
  TeleportationAbility enemy_teleport_{25, 5};
};

template <typename LevelGeneration>
void Game<LevelGeneration>::PreparingForNextLevel() {
  enemies_.clear();
  friends_.clear();
  enemies_storage_.clear();
  friends_storage_.clear();
  factories_.clear();

  playing_robot_.ClearStatuses();
  playing_robot_.ChangeEnergy(playing_robot_.GetMaxEnergy());
  playing_robot_.ChangeSpeed(playing_robot_.GetMaxSpeed());
}

template <typename LevelGeneration>
void Game<LevelGeneration>::AssemblyNewLevel() {
  level_generation_.GenerateLevel(count_level_, board_game_, playing_robot_,
                                  enemies_, enemies_storage_, friends_,
                                  friends_storage_, factories_);
  int x = playing_robot_.GetX();
  int y = playing_robot_.GetY();
  board_game_.ChangeCellExplored(x, y);
  board_game_.ChangeCellVision(x, y, playing_robot_.GetVisionDistance());
  AssignEnemyAbilities();
}

template <typename LevelGeneration>
void Game<LevelGeneration>::AssignEnemyAbilities() {
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<int> dist(0, 1);

  for (Robot* enemy : enemies_) {
    if (enemy == nullptr) continue;
    if (!enemy->HasAbility()) {
      if (dist(gen) == 0) {
        enemy->AddAbility(&enemy_heal_);
      } else {
        enemy->AddAbility(&enemy_teleport_);
      }
    }
  }
}

template <typename LevelGeneration>
bool Game<LevelGeneration>::InitializationLevel() {
  count_level_ = 1;
  if (!level_generation_.HasLevel(count_level_)) return false;
  PreparingForNextLevel();
  AssemblyNewLevel();
  return true;
}

template <typename LevelGeneration>
bool Game<LevelGeneration>::TransitionToNextLevel() {
  ++count_level_;
  if (!level_generation_.HasLevel(count_level_)) return false;
  PreparingForNextLevel();
  AssemblyNewLevel();
  return true;
}

template <typename LevelGeneration>
void Game<LevelGeneration>::CheckKillsAndExperience(int enemies_before,
                                                    bool& leveled_up) {
  int enemies_after = game_cycle_.NumberOfLiveEnemies();
  if (enemies_after < enemies_before) {
    int killed = enemies_before - enemies_after;
    if (playing_robot_.AddExperience(20 * killed)) {
      leveled_up = true;
    }
  }
}

template <typename LevelGeneration>
bool Game<LevelGeneration>::ActionInLevel(Command cmd, bool& leveled_up) {
  int enemies_before = game_cycle_.NumberOfLiveEnemies();
  bool res_cycle = game_cycle_.PlayerRobotCycle(cmd);
  if (res_cycle) {
    CheckKillsAndExperience(enemies_before, leveled_up);
  }

  if (playing_robot_.GetSpeed() == playing_robot_.GetMaxSpeed() && res_cycle) {
    for (RobotFactory& factory : factories_) {
      factory.OnTurn(board_game_, enemies_, enemies_storage_);
    }
    AssignEnemyAbilities();
  }
  return res_cycle;
}

template <typename LevelGeneration>
bool Game<LevelGeneration>::UsePlayerAbility(size_t ability_index, int x,
                                             int y, bool& level_up) {
  int enemies_before = game_cycle_.NumberOfLiveEnemies();
  bool success = game_cycle_.UsePlayerAbility(ability_index, x, y);
  if (success) {
    CheckKillsAndExperience(enemies_before, level_up);
  }
  return success;
}

template <typename LevelGeneration>
std::vector<StatusData> Game<LevelGeneration>::ExportStatuses(
    const std::vector<IStatus*>& statuses) const {
  std::vector<StatusData> result;
  for (const IStatus* st : statuses) {
    if (st == nullptr) continue;
    StatusData s;
    s.name = st->GetName();
    s.value = st->GetValue();
    s.damage = st->GetDamage();
    result.push_back(s);
  }
  return result;
}

template <typename LevelGeneration>
AiRobotData Game<LevelGeneration>::ExportAiRobot(const Robot* robot) const {
  AiRobotData r;
  r.health = robot->GetHealth();
  r.max_health = robot->GetMaxHealth();
  r.attack = robot->GetAttack();
  r.energy = robot->GetEnergy();
  r.max_energy = robot->GetMaxEnergy();
  r.x = robot->GetX();
  r.y = robot->GetY();
  r.speed = robot->GetSpeed();
  r.max_speed = robot->GetMaxSpeed();
  r.vision_distance = robot->GetVisionDistance();

  if (robot->GetAbilitiesCount() > 0 && robot->GetAbility(0) != nullptr) {
    std::string name = robot->GetAbility(0)->GetName();
    if (name == "Heal") {
      r.ability = "HEAL";
    } else if (name == "Teleport") {
      r.ability = "TELEPORT";
    }
  }
  r.statuses = ExportStatuses(robot->GetStatuses());
  return r;
}

template <typename LevelGeneration>
IStatus* Game<LevelGeneration>::CreateStatusFromData(
    const StatusData& data) const {
  if (data.name == "Shield") return new Shield(data.value);
  if (data.name == "Burn") return new Burn(data.damage, data.value);
  if (data.name == "Slowdown") return new SlownDown(data.value);
  if (data.name == "Overload") return new Overload();
  return nullptr;
}

template <typename LevelGeneration>
GameSaveData Game<LevelGeneration>::ExportState(
    const std::string& mode_name) const {
  GameSaveData data;
  data.mode = mode_name;
  data.level = count_level_;
  data.field_length = board_game_.GetLenght();
  data.field_height = board_game_.GetHeight();
  data.render_mode = board_game_.GetRenderMode();

  data.cells.reserve(static_cast<size_t>(data.field_length) *
                     data.field_height);
  for (int y = 0; y < data.field_height; ++y) {
    for (int x = 0; x < data.field_length; ++x) {
      const PlayingCell& cell = board_game_.GetCell(x, y);
      CellData c;
      c.x = x;
      c.y = y;
      c.good_for_step = cell.IsGoodForStep();
      c.explored = cell.GetExplored();
      c.factory_part = cell.GetFactoryPart();
      c.statuses = ExportStatuses(cell.GetStatuses());
      data.cells.push_back(c);
    }
  }

  for (const IAbility* ab : all_player_abilities_) {
    data.ability_upgrades.push_back(ab->GetUpgradeCount());
  }

  PlayerData& p = data.player;
  p.health = playing_robot_.GetHealth();
  p.max_health = playing_robot_.GetMaxHealth();
  p.attack = playing_robot_.GetAttack();
  p.energy = playing_robot_.GetEnergy();
  p.max_energy = playing_robot_.GetMaxEnergy();
  p.quantity_for_next_rank = playing_robot_.GetQuantityForNextRank();
  p.rank = playing_robot_.GetRank();
  p.experience = playing_robot_.GetExperience();
  p.x = playing_robot_.GetX();
  p.y = playing_robot_.GetY();
  p.speed = playing_robot_.GetSpeed();
  p.max_speed = playing_robot_.GetMaxSpeed();
  p.vision_distance = playing_robot_.GetVisionDistance();
  p.statuses = ExportStatuses(playing_robot_.GetStatuses());

  for (size_t i = 0; i < playing_robot_.GetAbilitiesCount(); ++i) {
    const IAbility* ab = playing_robot_.GetAbility(i);
    for (size_t idx = 0; idx < all_player_abilities_.size(); ++idx) {
      if (ab == all_player_abilities_[idx]) {
        p.ability_indices.push_back(idx);
        break;
      }
    }
  }

  for (const Robot* enemy : enemies_) {
    if (enemy != nullptr) {
      data.enemies.push_back(ExportAiRobot(enemy));
    }
  }
  for (const Robot* friend_bot : friends_) {
    if (friend_bot != nullptr) {
      data.friends.push_back(ExportAiRobot(friend_bot));
    }
  }

  for (const RobotFactory& factory : factories_) {
    FactoryData f;
    f.x = factory.GetX();
    f.y = factory.GetY();
    f.interval_spawn = factory.GetIntervalSpawn();
    f.turns_until_spawn = factory.GetTurnsUntilSpawn();
    const Robot& tpl = factory.GetEnemyTemplate();
    f.template_health = tpl.GetHealth();
    f.template_max_health = tpl.GetMaxHealth();
    f.template_attack = tpl.GetAttack();
    f.template_energy = tpl.GetEnergy();
    f.template_max_energy = tpl.GetMaxEnergy();
    f.template_exp_next = tpl.GetQuantityForNextRank();
    f.template_speed = tpl.GetSpeed();
    f.template_max_speed = tpl.GetMaxSpeed();
    f.template_vision = tpl.GetVisionDistance();
    data.factories.push_back(f);
  }

  return data;
}

template <typename LevelGeneration>
bool Game<LevelGeneration>::ImportState(const GameSaveData& data) {
  if (!level_generation_.HasLevel(data.level)) return false;
  if (data.ability_upgrades.size() != all_player_abilities_.size()) {
    return false;
  }

  count_level_ = data.level;
  enemies_.clear();
  friends_.clear();
  enemies_storage_.clear();
  friends_storage_.clear();
  factories_.clear();

  board_game_.Reset(data.field_length, data.field_height);
  board_game_.SetRenderMode(data.render_mode);

  for (const CellData& c : data.cells) {
    board_game_.ChangeCellGoodForStep(c.x, c.y, c.good_for_step);
    if (c.explored) {
      board_game_.ChangeCellExplored(c.x, c.y);
    }
    if (c.factory_part > 0) {
      board_game_.ChangeCellFree(c.x, c.y, false);
      board_game_.ChangeCellFactory(c.x, c.y, c.factory_part);
    }
    for (const StatusData& st : c.statuses) {
      board_game_.AddCellStatus(c.x, c.y, CreateStatusFromData(st));
    }
  }

  player_strike_around_ = StrikeAroundOne(20, 30, 1);
  player_long_strike_ = LongRangeStrike(25, 25, 5);
  player_heal_ = HealAbility(30, 20, 10);
  player_teleport_ = TeleportationAbility(35, 5);
  for (size_t i = 0; i < all_player_abilities_.size(); ++i) {
    for (int u = 0; u < data.ability_upgrades[i]; ++u) {
      all_player_abilities_[i]->Upgrade();
    }
  }

  const PlayerData& p = data.player;
  playing_robot_.ClearStatuses();
  playing_robot_.ClearAbilities();
  playing_robot_.ChangeMaxHealth(p.max_health);
  playing_robot_.ChangeHealth(p.health);
  playing_robot_.ChangeAttack(p.attack);
  playing_robot_.ChangeMaxEnergy(p.max_energy);
  playing_robot_.ChangeEnergy(p.energy);
  playing_robot_.ChangeQuantityForNextRank(p.quantity_for_next_rank);
  playing_robot_.ChangeRank(p.rank);
  playing_robot_.ChangeExperience(p.experience);
  playing_robot_.ChangePosition(p.x, p.y);
  playing_robot_.ChangeMaxSpeed(p.max_speed);
  playing_robot_.ChangeSpeed(p.speed);
  playing_robot_.ChangeVisionDistance(p.vision_distance);

  for (size_t idx : p.ability_indices) {
    playing_robot_.AddAbility(all_player_abilities_[idx]);
  }
  for (const StatusData& st : p.statuses) {
    playing_robot_.ApplyStatus(CreateStatusFromData(st));
  }
  board_game_.ChangeCellFree(p.x, p.y, false);
  board_game_.ChangeCellRobot(p.x, p.y, &playing_robot_);

  enemies_storage_.reserve(data.enemies.size() + 64);
  for (const AiRobotData& r : data.enemies) {
    enemies_storage_.emplace_back(r.health, r.max_health, r.attack, r.energy,
                                  r.max_energy, 100, false, true, r.speed,
                                  r.max_speed, r.vision_distance);
  }
  for (size_t i = 0; i < enemies_storage_.size(); ++i) {
    const AiRobotData& r = data.enemies[i];
    Robot& bot = enemies_storage_[i];
    bot.ChangePosition(r.x, r.y);
    if (r.ability == "HEAL") {
      bot.AddAbility(&enemy_heal_);
    } else if (r.ability == "TELEPORT") {
      bot.AddAbility(&enemy_teleport_);
    }
    for (const StatusData& st : r.statuses) {
      bot.ApplyStatus(CreateStatusFromData(st));
    }
    enemies_.push_back(&bot);
    if (bot.GetHealth() > 0) {
      board_game_.ChangeCellFree(r.x, r.y, false);
      board_game_.ChangeCellRobot(r.x, r.y, &bot);
    }
  }

  friends_storage_.reserve(data.friends.size() + 16);
  for (const AiRobotData& r : data.friends) {
    friends_storage_.emplace_back(r.health, r.max_health, r.attack, r.energy,
                                  r.max_energy, 100, true, true, r.speed,
                                  r.max_speed, r.vision_distance);
  }
  for (size_t i = 0; i < friends_storage_.size(); ++i) {
    const AiRobotData& r = data.friends[i];
    Robot& bot = friends_storage_[i];
    bot.ChangePosition(r.x, r.y);
    for (const StatusData& st : r.statuses) {
      bot.ApplyStatus(CreateStatusFromData(st));
    }
    friends_.push_back(&bot);
    if (bot.GetHealth() > 0) {
      board_game_.ChangeCellFree(r.x, r.y, false);
      board_game_.ChangeCellRobot(r.x, r.y, &bot);
    }
  }

  factories_.reserve(data.factories.size());
  for (const FactoryData& f : data.factories) {
    Robot tpl(f.template_health, f.template_max_health, f.template_attack,
              f.template_energy, f.template_max_energy, f.template_exp_next,
              false, true, f.template_speed, f.template_max_speed,
              f.template_vision);
    RobotFactory factory(f.x, f.y, f.interval_spawn, tpl);
    factory.SetTurnsUntilSpawn(f.turns_until_spawn);
    factories_.push_back(factory);
  }

  board_game_.ChangeCellExplored(p.x, p.y);
  board_game_.ChangeCellVision(p.x, p.y, playing_robot_.GetVisionDistance());
  return true;
}

#endif  