#include <random>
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
        if (num_level <= 5){ 
            playing_field = PlayingField(RandomNumber(border_1_, border_2_),
                            RandomNumber(border_1_, border_2_));
        }else if (num_level <= 12){// 13-20

        } else if (num_level <= 20){ // 21-30

        }else { // 31-40

        }

}