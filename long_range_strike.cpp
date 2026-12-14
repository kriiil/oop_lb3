#include "robot.h"
#include "playing_field.h"
#include "long_range_strike.h"
#include "burn_status.h"

LongRangeStrike::LongRangeStrike(int cost, int damage, int up, 
                                int burn_damage, int burn_duration) 
    : cost_(cost), damage_(damage), up_(up),
    burn_damage_(burn_damage), burn_duration_(burn_duration) {}

bool LongRangeStrike::Apply(Robot& robot, PlayingField& field, 
                int x, int y){
    if (robot.GetEnergy() < cost_){
        return false;
    }

    int robot_x = robot.GetX();
    int robot_y = robot.GetY();
    Robot* purpose = nullptr;
    int hit_x = -1;
    int hit_y = -1;

    for (int step = 1; step <= MAX_DISTANCE_STRIKE; ++step) {
        int check_x = robot_x + x * step;
        int check_y = robot_y + y * step;
        
        if (!field.CheckValidCoord(check_x, check_y) || 
            !field.GetCell(check_x, check_y).IsGoodForStep()) {
            break; 
        }

        Robot* occupant = field.GetCell(check_x, check_y).GetRobotOnCell();
        if (occupant != nullptr){
            if (occupant->GetPlayer() == robot.GetPlayer()){
                break;
            }
            purpose = occupant; 
            hit_x = check_x;
            hit_y = check_y;
            break;
        }
    }

    if (purpose == nullptr){
        return false;
    }

    purpose->TakeDamage(damage_);
    purpose->ApplyStatus(new Burn(burn_damage_, burn_duration_));
    if (purpose->GetHealth() <= 0){
        field.KillRobotCoord(hit_x,hit_y);
    }

    robot.ChangeEnergy(robot.GetEnergy() - cost_);
    return true;
}

int LongRangeStrike::GetEnergyApply() const {
    return cost_;
}

std::string LongRangeStrike::GetName() const {
  return "Long range strike";
}

bool LongRangeStrike::Upgrade(){ 
    damage_+=up_;
    ++upgrade_count_;
    return true;
}

bool LongRangeStrike::RequiresCoord() const {return true;}
int LongRangeStrike::GetUpgradeCount() const{return upgrade_count_; }