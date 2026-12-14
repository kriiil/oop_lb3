#ifndef RANDOM_LEVEL_GENERATOR_H
#define RANDOM_LEVEL_GENERATOR_H

#include <vector>
#include "endless_level_generator.h"
#include "playing_field.h"
#include "robot.h"
#include "robot_factory.h"

template <int LevelsCount>
class RandomLevel{
    public: 
      bool HasLevel(int num_level) const {
        return num_level >= 1 && num_level <= LevelsCount;
      }

      void GenerateLevel(int num_level, PlayingField& playing_field, 
        Robot& playing_robot, std::vector<Robot*>& enemies,
        std::vector<Robot>& enemies_storage, std::vector<Robot*>& friends,
        std::vector<Robot>& friends_storage, std::vector<RobotFactory>& factories){
            
        generator_.GenerateLevel(num_level, playing_field, playing_robot, enemies,
                    enemies_storage, friends, friends_storage, factories);
        }
    private:
      EndlessLevel generator_;
};


#endif