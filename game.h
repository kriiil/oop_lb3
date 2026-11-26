#ifndef GAME_H
#define GAME_H

#include <vector>
#include <random>

#include "ability.h"
#include "robot.h"
#include "playing_field.h"
#include "robot_factory.h"
#include "strike_around_one.h"
#include "teleportation.h"
#include "heal.h"
#include "long_range_strike.h"
#include "game_cycle.h"

template <typename LevelGeneration>

class Game{
    public:
      bool InitializationLevel();
      //bool check_level(); отделльыне проверки для всего  
      bool TransitionToNextLevel();
      bool ActionInLevel();
      
      //void getter_level(); -- нужны геттеры для всего 

    private: 
      void PreparingForNextLevel();
      void AssemblyNewLevel();

      LevelGeneration level_generation_; 
      int count_level_ = 1;

      PlayingField board_game_{2,2};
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
          &player_teleport_
      };
      
      GameCycle game_cycle_{board_game_, &playing_robot_, 
                            enemies_, friends_, all_player_abilities_};

      HealAbility enemy_heal_{20, 15, 5};
      TeleportationAbility enemy_teleport_{25, 5};
      void AssignEnemyAbilities();
};

template <typename LevelGeneration>
void Game<LevelGeneration>::PreparingForNextLevel(){
    enemies_.clear(); 
    friends_.clear();
    enemies_storage_.clear();
    friends_storage_.clear();
    factories_.clear();
    
    playing_robot_.ClearStatuses();
    playing_robot_.ChangeEnergy(playing_robot_.GetMaxEnergy());
}

template <typename LevelGeneration>
void Game<LevelGeneration>::AssemblyNewLevel(){
    level_generation_.GenerateLevel(count_level_, board_game_, playing_robot_, enemies_, 
                enemies_storage_, friends_, friends_storage_, factories_); 
    AssignEnemyAbilities();
}

template <typename LevelGeneration>
void Game<LevelGeneration>::AssignEnemyAbilities(){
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

#endif