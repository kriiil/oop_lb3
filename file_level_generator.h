#ifndef FILE_LEVEL_GENERATOR_H
#define FILE_LEVEL_GENERATOR_H

#include <vector>
#include <string>
#include "playing_field.h"
#include "robot.h"
#include "robot_factory.h"

class FileLevel{
    public:
        bool HasLevel(int num_level) const; 
        void GenerateLevel(int num_level, PlayingField& playing_field, 
            Robot& playing_robot, std::vector<Robot*>& enemies,
            std::vector<Robot>& enemies_storage, std::vector<Robot*>& friends,
            std::vector<Robot>& friends_storage, std::vector<RobotFactory>& factories);
    private:
            std::string StringPattern(int num_level) const; 
};

#endif