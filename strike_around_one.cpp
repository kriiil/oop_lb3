#include "strike_around_one.h"
#include "robot.h"
#include "playing_field.h"
#include "overload_status.h"

StrikeAroundOne::StrikeAroundOne(int damage, int cost, int up)
    : damage_(damage), cost_(cost), up_(up) {}

bool StrikeAroundOne::Apply(Robot& robot, PlayingField& field, 
                int x, int y){
    if (robot.GetEnergy() < cost_){
        return false;
    }
    int robot_x = robot.GetX();
    int robot_y = robot.GetY();
    for (int dx = -distance_; dx <= distance_; ++dx) {
    for (int dy = -distance_; dy <= distance_; ++dy) {
        if (dx == 0 && dy == 0) continue; 
        if (std::abs(dx) + std::abs(dy) <= distance_) { 
            int curr_x = robot_x + dx;
            int curr_y = robot_y + dy;
        if (!field.CheckValidCoord(curr_x, curr_y)){
            continue;
        }

        const PlayingCell& cell = field.GetCell(curr_x, curr_y);
        Robot* purpose = cell.GetRobotOnCell();
        if (purpose != nullptr && 
            purpose->GetPlayer() != robot.GetPlayer()){
            purpose->TakeDamage(damage_);
            purpose->ApplyStatus(new Overload());
            if (purpose->GetHealth() <= 0 ){
                field.KillRobotCoord(curr_x, curr_y);
            }
        }
    }
} }
    robot.ChangeEnergy(robot.GetEnergy() - cost_); 
    return true;
}

int StrikeAroundOne::GetEnergyApply() const{
    return cost_;
}
std::string StrikeAroundOne::GetName() const {
  return "Strike around";
}

bool StrikeAroundOne::Upgrade(){
    distance_+= up_;
    ++upgrade_count_;
    return true; 
}

bool StrikeAroundOne::RequiresCoord() const {return false;}
int StrikeAroundOne::GetUpgradeCount() const {return upgrade_count_; }