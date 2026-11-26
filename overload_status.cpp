#include "overload_status.h"

std::string Overload::GetName() const{
    return "Overload";
}

int Overload::GetValue() const{
    return 1;
}

void Overload::OnTurnEnd(Robot&){}

bool Overload::IsExpired() const{
    return !is_active_;
}

bool Overload::Merge(const IStatus& other){
    if (other.GetName() != GetName()){
        return false;
    }
    is_active_ = true; 
    return true;
}

int Overload::DamageOnShield(int outside_damage) {
  return outside_damage;
}

int Overload::GetDamage() const { return 0; }

bool Overload::Block(){
    if (is_active_){
        is_active_ = false;
        return true;
    } return false; 
}