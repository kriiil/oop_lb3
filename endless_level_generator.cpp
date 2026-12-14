#include <random>
#include <cmath>
#include <algorithm>
#include "endless_level_generator.h"
#include "ability.h"
#include "burn_status.h"
#include "slowdown_status.h"
#include "overload_status.h"
#include "shield_status.h"

bool EndlessLevel::HasLevel(int num_level) const{
    return true; 
}

int EndlessLevel::RandomNumber(int min, int max){
    std::random_device rd; 
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(min, max);
    return dist(gen); 
}

void EndlessLevel::GenerateLevel(int num_level, PlayingField& playing_field, Robot& playing_robot,
    std::vector<Robot*>& enemies, std::vector<Robot>& enemies_storage, 
    std::vector <Robot*>& friends, std::vector<Robot>& friends_storage,
    std::vector<RobotFactory>& factories){
        if (num_level <= kLevelBored1){ 
            playing_field.Reset(RandomNumber(kBorder1, kBorder2),
                            RandomNumber(kBorder1, kBorder2));
        }else if (num_level <= kLevelBored2){
            playing_field.Reset(RandomNumber(kBorder2+1, kBorder3),
                            RandomNumber(kBorder2+1, kBorder3));
        } else if (num_level <= kLevelBored3){
            playing_field.Reset(RandomNumber(kBorder3+1, kBorder4),
                            RandomNumber(kBorder3+1, kBorder4));
        }else { 
            playing_field.Reset(RandomNumber(kBorder4+1, kBorder5),
                            RandomNumber(kBorder4+1, kBorder5));
        }

        LocationRobot(playing_field, playing_robot); 
        GenerateWalls(playing_field); 
        LocationFactory(num_level, playing_field, factories); 
        SpawnAiRobots(num_level, playing_field, enemies, enemies_storage,
                    friends, friends_storage); 
        StatusesOnCell(num_level, playing_field); 
}


void EndlessLevel::LocationRobot(PlayingField& playing_field, Robot& playing_robot){
    reserve_cells_.clear();
    int x_robot = RandomNumber(0, playing_field.GetLenght() - 1);
    int y_robot = RandomNumber(0, playing_field.GetHeight() - 1); 
    playing_robot.ChangePosition(x_robot, y_robot); 
    playing_field.ChangeCellFree(x_robot, y_robot, false); 
    playing_field.ChangeCellRobot(x_robot, y_robot, &playing_robot);

    reserve_cells_.push_back({std::min(x_robot+1, playing_field.GetLenght() - 1), y_robot});
    reserve_cells_.push_back({std::max(x_robot - 1, 0), y_robot});
    reserve_cells_.push_back({x_robot,std::min(y_robot + 1, playing_field.GetHeight() - 1)});
    reserve_cells_.push_back({x_robot,std::max(y_robot - 1, 0)});

}

void EndlessLevel::GenerateWalls(PlayingField& playing_field){
    int num_impossible_cell = static_cast<int>(std::floor(playing_field.GetHeight()*playing_field.GetLenght()*0.15));
    while (num_impossible_cell>0){
        int x_cell = RandomNumber(0, playing_field.GetLenght()-1); 
        int y_cell = RandomNumber(0, playing_field.GetHeight()-1);
        if (ChecksCells(x_cell, y_cell) && playing_field.CheckValidCell(x_cell, y_cell)){
            --num_impossible_cell;
            playing_field.ChangeCellGoodForStep(x_cell, y_cell, false); 
        }
    }
}

bool EndlessLevel::ChecksCells(int x_cell, int y_cell){
    for (size_t i = 0; i < reserve_cells_.size(); i++){
        if (reserve_cells_[i][0] == x_cell && reserve_cells_[i][1] == y_cell){
            return false;
        }
    } return true; 
}

void EndlessLevel::LocationFactory(int num_level, PlayingField& playing_field, 
            std::vector<RobotFactory>& factories){
        Robot enemy_samplpe{30+(num_level)*10, 30+(num_level)*10, 10+(num_level)*3,
                            30+(num_level*3), 30+(num_level*3), std::max(35, 100 - (num_level*3)), 
                            false, true, 1+static_cast<int>(num_level*0.5), 1+static_cast<int>(num_level*0.5),
                            1+static_cast<int>(num_level*0.5)};

        bool flag_good_for_factory = false; 
        int factories_needed = (num_level > kLevelBored2) ? 2 : 1;
        int attempt = 100;
        int x_cell; 
        int y_cell; 
        while (factories_needed > 0 && attempt > 0){
            x_cell = RandomNumber(0, playing_field.GetLenght()-2); 
            y_cell = RandomNumber(0, playing_field.GetHeight()-2);

            std::vector<std::vector<int>> possible_cells = {{x_cell, y_cell+1}, 
            {x_cell+1, y_cell}, {x_cell, y_cell}, {x_cell+1, y_cell+1}}; 

            int num_cell_flag = 0;
            for (int i=0; i<4; i++){
                int cuur_x = possible_cells[i][0];
                int curr_y = possible_cells[i][1];
                if (!playing_field.CheckValidCoord(cuur_x, curr_y) ||
                    !playing_field.CheckValidCell(cuur_x, curr_y) || !ChecksCells(cuur_x, curr_y)){
                        attempt--; 
                        num_cell_flag = 0;
                        break;
                }else { num_cell_flag++; }
            }if (num_cell_flag == 4) {
                flag_good_for_factory = true;
            }

         if (flag_good_for_factory){
            factories.emplace_back(x_cell, y_cell, 
                std::max(2, 8-(num_level/2)), enemy_samplpe);
                factories.back().MakeFactory(playing_field);
                factories_needed--; 
                flag_good_for_factory = false;
        } 
    }

}
void EndlessLevel::SpawnAiRobots(int num_level, PlayingField& playing_field, 
                std::vector<Robot*>& enemies, std::vector<Robot>& enemies_storage, 
                std::vector <Robot*>& friends, std::vector<Robot>& friends_storage){
        enemies_storage.reserve(playing_field.GetHeight() * playing_field.GetLenght()); 
        friends_storage.reserve(playing_field.GetHeight()*playing_field.GetLenght()); 

        int num_enemy_on_field = std::min(15, 3 + num_level/2);
        int num_friends_on_field = std::min(7, 2+(num_level/2));
        Robot enemy_robot_samplpe{30+(num_level)*10, 30+(num_level)*10, 10+(num_level)*3,
            30+(num_level*3), 30+(num_level*3), std::max(35, 100 - (num_level*3)), 
            false, true, 1+static_cast<int>(num_level*0.5), 1+static_cast<int>(num_level*0.5),
            1+static_cast<int>(num_level*0.5)};

        Robot freind_robot_samplpe{30+(num_level)*10, 30+(num_level)*10, 10+(num_level)*3,
            30+(num_level*3), 30+(num_level*3), std::max(35, 100 - (num_level*3)), 
            true, true, 1+static_cast<int>(num_level*0.5), 1+static_cast<int>(num_level*0.5),
            1+static_cast<int>(num_level*0.5)};
        int attempt = 200;
        
        while ((num_enemy_on_field>0 || num_friends_on_field > 0) && attempt > 0 ){
            if (num_enemy_on_field > 0){ 
                int x_enemy = RandomNumber(0, playing_field.GetLenght() - 1); 
                int y_enemy = RandomNumber(0, playing_field.GetHeight() - 1);
                if (playing_field.CheckValidCell(x_enemy, y_enemy)){
                    enemies_storage.push_back(enemy_robot_samplpe);
                    enemies.push_back(&enemies_storage.back()); 
                    enemies.back()->ChangePosition(x_enemy, y_enemy); 
                    playing_field.ChangeCellFree(x_enemy, y_enemy, false);
                    playing_field.ChangeCellRobot(x_enemy, y_enemy, enemies.back()); 
                    --num_enemy_on_field;
                }else{attempt--; }
            } else if (num_friends_on_field > 0){
                int x_friend = RandomNumber(0, playing_field.GetLenght() - 1); 
                int y_friend = RandomNumber(0, playing_field.GetHeight() - 1);
                if (playing_field.CheckValidCell(x_friend, y_friend)){
                    friends_storage.push_back(freind_robot_samplpe); 
                    friends.push_back(&friends_storage.back()); 
                    friends.back()->ChangePosition(x_friend, y_friend); 
                    playing_field.ChangeCellFree(x_friend, y_friend, false); 
                    playing_field.ChangeCellRobot(x_friend, y_friend, friends.back());
                    --num_friends_on_field;
                }else {attempt--; }
            }
        }  
    }
void EndlessLevel::StatusesOnCell(int num_level, PlayingField& playing_field){
    int chance_two = std::min(25, 10+(num_level-1)*2); 
    int chance_one = std::min(45, 20+(num_level-1)*3);
    int duration = 1+(num_level/2);
    int damage = 5+(num_level/2);

    for (int x = 0; x < playing_field.GetLenght(); x++){
        for (int y = 0; y < playing_field.GetHeight(); y++){ 
            if (!playing_field.CheckValidCell(x, y)){ continue; }
                int roll = RandomNumber(0,99); 
                int count = 0 ; 
                if (roll < chance_two){ count = 2; }
                else if (roll < chance_one + chance_two){ count = 1; }
                for (int i =0; i < count; ++i){
                    int type = RandomNumber(0,3); 
                    switch (type)
                    {
                    case 0:
                        playing_field.AddCellStatus(x,y, new SlownDown(duration)); 
                        break;
                    case 1: 
                        playing_field.AddCellStatus(x,y,new Burn(damage,duration));
                        break;
                    case 2: 
                        playing_field.AddCellStatus(x,y,new Overload());
                        break;
                    case 3:
                        playing_field.AddCellStatus(x,y, new Shield(damage)); 
                        break;
                    }
                }

        }
    }
}