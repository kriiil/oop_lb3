#include "teleportation.h"
#include "robot.h"
#include "playing_field.h"


TeleportationAbility::TeleportationAbility(int cost, int up)
    : cost_ (cost), up_(up) {}

bool TeleportationAbility::Apply(Robot& robot, PlayingField& field, 
                int x, int y){
    if (robot.GetEnergy() < cost_){
        return false;
    }

    int robot_x = robot.GetX();
    int robot_y = robot.GetY();
    int orientation_x = -1;
    int otientation_y = -1;

    for (int step = MAX_DISTANCE; step >= 1; --step){
        int check_x = robot_x + x*step;
        int check_y = robot_y + y*step;

        if (field.CheckValidCoord(check_x, check_y) && 
            field.CheckValidCell(check_x, check_y)){
                orientation_x = check_x;
                otientation_y = check_y;
                break;
            }
    }

    if (orientation_x == -1 || otientation_y == -1){
        return false;
    }

    field.ChangeCellFree(robot_x, robot_y, true);
    field.ChangeCellRobot(robot_x, robot_y, nullptr);

    robot.ChangePosition(orientation_x,otientation_y);

    field.ChangeCellFree(orientation_x,otientation_y,false);
    field.ChangeCellRobot(orientation_x,otientation_y, &robot);

    robot.ChangeEnergy(robot.GetEnergy() - cost_);
    return true;
}

int TeleportationAbility::GetEnergyApply() const{
    return cost_;
}

std::string TeleportationAbility::GetName() const {
  return "Teleport";
}

bool TeleportationAbility::Upgrade(){
    if (cost_ - up_>= MIN_COST){
        cost_-=up_; 
    }else { cost_ = MIN_COST; }
    ++upgrade_count_;
    return true; 
}

bool TeleportationAbility::RequiresCoord() const{return true;}
int TeleportationAbility::GetUpgradeCount() const { return upgrade_count_; }
