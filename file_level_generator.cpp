#include <fstream>
#include <string>
#include <algorithm>
#include "file_level_generator.h"
#include "burn_status.h"
#include "slowdown_status.h"
#include "overload_status.h"
#include "shield_status.h"


bool FileLevel::HasLevel(int num_level) const{
    std::ifstream file(StringPattern(num_level));
    return file.is_open();
}

std::string FileLevel::StringPattern(int num_level) const{
    return "levels/level_" + std::to_string(num_level) + ".txt"; 
}


void FileLevel::GenerateLevel(int num_level, PlayingField& playing_field, 
        Robot& playing_robot, std::vector<Robot*>& enemies,
        std::vector<Robot>& enemies_storage, std::vector<Robot*>& friends,
        std::vector<Robot>& friends_storage, std::vector<RobotFactory>& factories){
    std::ifstream file(StringPattern(num_level));
    if (!file.is_open()){ 
        return; 
    }
    int lenght; 
    int height; 
    file >> lenght >> height; 
    playing_field.Reset(lenght, height);
    enemies_storage.reserve(lenght*height); 
    friends_storage.reserve(lenght*height); 

    Robot enemy_robot_samplpe{30+(num_level)*10, 30+(num_level)*10, 10+(num_level)*3,
            30+(num_level*3), 30+(num_level*3), std::max(35, 100 - (num_level*3)), 
            false, true, 1+static_cast<int>(num_level*0.5), 1+static_cast<int>(num_level*0.5),
            1+static_cast<int>(num_level*0.5)};

    Robot freind_robot_samplpe{30+(num_level)*10, 30+(num_level)*10, 10+(num_level)*3,
            30+(num_level*3), 30+(num_level*3), std::max(35, 100 - (num_level*3)), 
            true, true, 1+static_cast<int>(num_level*0.5), 1+static_cast<int>(num_level*0.5),
            1+static_cast<int>(num_level*0.5)};

    int duration = 1+(num_level/2);
    int damage = 5+(num_level/2);

    for (int y= 0; y < height; y++){
        std::string row;
        if (!(file>>row)) {break;}
        for (int x =0; x < lenght; x++){
            char symbol = row[x]; 
            switch (symbol){
            case '.':
                break;
            case '#':
                playing_field.ChangeCellGoodForStep(x,y,false);
                break;
            case 'E': 
                enemies_storage.push_back(enemy_robot_samplpe);
                enemies.push_back(&enemies_storage.back()); 
                enemies.back()->ChangePosition(x,y);
                playing_field.ChangeCellFree(x,y, false);
                playing_field.ChangeCellRobot(x,y, enemies.back());
                break; 
            case 'F':
                friends_storage.push_back(freind_robot_samplpe); 
                friends.push_back(&friends_storage.back());
                friends.back()->ChangePosition(x,y);
                playing_field.ChangeCellFree(x,y, false);
                playing_field.ChangeCellRobot(x,y, friends.back()); 
                break;
            case 'B':
                factories.emplace_back(x,y, std::max(2, 8-(num_level/2)), 
                                        enemy_robot_samplpe);
                factories.back().MakeFactory(playing_field);
                break;
            case 'P':
                playing_robot.ChangePosition(x,y);
                playing_field.ChangeCellRobot(x,y,&playing_robot); 
                playing_field.ChangeCellFree(x,y,false);
                break;
            case '0': 
                playing_field.AddCellStatus(x,y, new SlownDown(duration)); 
                        break;
            case '1': 
                playing_field.AddCellStatus(x,y,new Burn(damage,duration));
                break;
            case '2': 
                playing_field.AddCellStatus(x,y,new Overload());
                break;
            case '3':
                playing_field.AddCellStatus(x,y, new Shield(damage)); 
                break;
            default:
                break;
            }
        } 

    }
}