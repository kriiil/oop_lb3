#ifndef TEST_LEVEL_H
#define TEST_LEVEL_H

#include <vector>
#include "playing_field.h"
#include "robot.h"
#include "robot_factory.h"
#include "field_render.h"
#include "game_cycle.h"

#include "strike_around_one.h"
#include "long_range_strike.h"
#include "heal.h"
#include "teleportation.h"

class TestLevel {
 public: 
  void GoToPlay();

 private:
  PlayingField board_game_{6, 8};
  Robot playing_robot_{100, 100, 15, 100, 100, 120, true, false, 3, 3, 2};
  std::vector<Robot*> enemies_;
  std::vector<Robot> enemies_storage_;
  std::vector<Robot*> friends_;
  std::vector<Robot> friends_storage_;
  RobotFactory factory_{4, 6, 3, Robot(50, 50, 1, 50, 50, 140, false, true, 5, 5, 3)};

  StrikeAroundOne player_strike_around_{20, 30, 1}; 
  LongRangeStrike player_long_strike_{25, 25, 5};   
  HealAbility player_heal_{30, 20, 10};              
  TeleportationAbility player_teleport_{35, 5};

  std::vector<IAbility*> all_player_abilities_{
      &player_strike_around_,
      &player_long_strike_,
      &player_heal_,
      &player_teleport_
  };

  HealAbility enemy_heal_{20, 15, 5};
  TeleportationAbility enemy_teleport_{25, 5};

  void MakeTestPlayingField();
  void AssignEnemyAbilities();
};

#endif  