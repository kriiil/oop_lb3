#include "burn_status.h"
#include "robot.h"

Burn::Burn(int damage, int duration)
    : damage_(damage), duration_(duration) {}

std::string Burn::GetName() const {
  return "Burn";
}

int Burn::GetValue() const {
  return duration_;
}

void Burn::OnTurnEnd(Robot& robot) {
  if (duration_ > 0) {
    robot.ChangeHealth(robot.GetHealth() - damage_);
    --duration_;
  }
}

int Burn::DamageOnShield(int outside_damage) {
  return outside_damage;
}

bool Burn::IsExpired() const {
  return duration_ <= 0;
}

bool Burn::Merge(const IStatus& other) {
  if (other.GetName() != GetName()) {
    return false;
  }
  duration_ += other.GetValue();
  return true;
}

int Burn::GetDamage() const {
  return damage_;
}