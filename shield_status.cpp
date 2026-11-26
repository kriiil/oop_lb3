#include "shield_status.h"

Shield::Shield(int shield_amount): shield_amount_(shield_amount){}

std::string Shield::GetName() const { return "Shield"; }

int Shield::GetValue() const {
    return shield_amount_;
}

bool Shield::Merge(const IStatus& other){
    if (other.GetName() != GetName()){
        return false;
    }
    shield_amount_ += other.GetValue();
    return true;
}

void Shield::OnTurnEnd(Robot&) {}

bool Shield::IsExpired() const {
    return shield_amount_ <= 0;
}

int Shield::GetDamage() const { return 0; }


int Shield::DamageOnShield(int outside_damage){
    if (outside_damage <= 0) return 0;
    if (outside_damage <= shield_amount_){
        shield_amount_ -= outside_damage;
        return 0;} 
    int damage_to_robot = outside_damage - shield_amount_;
    shield_amount_ = 0; 
    return damage_to_robot;
}