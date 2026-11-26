#include "slowdown_status.h"

SlownDown::SlownDown(int duration) : duration_(duration) {}

std::string SlownDown::GetName() const {
    return "Slowdown";
}

void SlownDown::OnTurnEnd(Robot&) {
    if (duration_ > 0){
        --duration_;
    }
}

bool SlownDown::IsExpired() const{
    return duration_ <= 0;
}

int SlownDown::DamageOnShield(int outside_damage) {
  return outside_damage;
}

int SlownDown::GetDamage() const { return 0; }

bool SlownDown::Merge(const IStatus& other){
    if (other.GetName() != GetName()){
        return false;
    }
    duration_ += other.GetValue();
    return true;
}

int SlownDown::GetValue() const {
    return duration_;
}