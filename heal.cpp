#include "robot.h"
#include "playing_field.h"
#include "heal.h"
#include "shield_status.h"

HealAbility::HealAbility(int heal_amount, int cost, int up) 
  : heal_amount_(heal_amount), cost_(cost), up_(up) {}

bool HealAbility::Apply(Robot& robot, PlayingField& field, 
                        int x, int y){
    if (robot.GetEnergy() < cost_){
        return false;
        }
    int current_hp = robot.GetHealth();
    int max_hp = robot.GetMaxHealth();
    int total_heal = current_hp + heal_amount_;

    if (total_heal > max_hp) {
        int excess = total_heal - max_hp;
        robot.ApplyStatus(new Shield(excess));
        robot.ChangeHealth(max_hp);
    } else {
        robot.ChangeHealth(total_heal);
    }

    robot.ChangeEnergy(robot.GetEnergy() - cost_);
    return true;
}

int HealAbility::GetEnergyApply() const{
    return cost_; 
}

std::string HealAbility::GetName() const {
  return "Heal";
}

bool HealAbility::Upgrade(){
  heal_amount_+= up_;
  ++upgrade_count_;
  return true;
}

bool HealAbility::RequiresCoord() const { return false; }
int HealAbility::GetUpgradeCount() const {return upgrade_count_; }