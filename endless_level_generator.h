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
      void LocationRobot(PlayingField& playing_field, Robot& playing_robot); 
      void GenerateWalls(PlayingField& playing_field); 
      void LocationFactory(int num_level, PlayingField& playing_field, std::vector<RobotFactory>& factories); 
      void SpawnAiRobots(int num_level, PlayingField& playing_field, 
                        std::vector<Robot*>& enemies, std::vector<Robot>& enemies_storage, 
                        std::vector <Robot*>& friends, std::vector<Robot>& friends_storage);
      void StatusesOnCell(int num_level, PlayingField& playing_field);
      int RandomNumber(int min, int max);  

      int const kBorder1 = 6; 
      int const kBorder2 = 12; 
      int const kBorder3 = 20;
      int const kBorder4 = 30; 
      int const kBorder5 = 40;
        
      int const kLevelBored1 = 5;
      int const kLevelBored2 = 12; 
      int const kLevelBored3 = 20; 

      std::vector<std::vector<int>> reserve_cells_; 
      bool ChecksCells(int x_cell, int y_cell);
};

#endif 
