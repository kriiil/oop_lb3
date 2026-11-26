#ifndef ENDLESS_LEVEL_GENERATOR_H
#define ENDLESS_LEVEL_GENERATOR_H

#include <vector>
#include "robot.h"
#include "playing_field.h"
#include "robot_factory.h"

class EndlessLevel{
    public: 
      bool HasLevel(int num_level) const;
      void GenerateLevel(int num_level, PlayingField& playing_field, Robot& playing_robot,
            std::vector<Robot*>& enemies, std::vector<Robot>& enemies_storage, 
            std::vector <Robot*>& friends, std::vector<Robot>& friends_storage,
            std::vector<RobotFactory>& factories); 
    private:
      bool LocationRobot(PlayingField& playing_field, Robot& playing_robot); 
      void GenerateWalls(PlayingField& playing_field); 
      bool LocationFactory(int num_level, PlayingField& playing_field, std::vector<RobotFactory>& factories); 
      bool SpawnAiRobots(int num_level, PlayingField& playing_field, 
                        std::vector<Robot*>& enemies, std::vector<Robot>& enemies_storage, 
                        std::vector <Robot*>& friends, std::vector<Robot>& friends_storage);
      void StatusesOnCell(int num_level, PlayingField& playing_field);
      int RandomNumber(int min, int max);  

      int const border_1_ = 6; 
      int const border_2_ = 12; 
      int const border_3_ = 20;
      int const border_4_ = 30; 
      int const border_5_ = 40;
};

#endif 
