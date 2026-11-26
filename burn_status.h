#ifndef BURN_STATUS_H
#define BURN_STATUS_H

#include <string>
#include "status.h"

class Burn: public IStatus {
 public:
  Burn(int damage, int duration);

  std::string GetName() const override;
  int GetValue() const override;
  void OnTurnEnd(Robot& robot) override;
  bool IsExpired() const override;
  bool Merge(const IStatus& other) override;
  int DamageOnShield(int outside_damage) override;
  int GetDamage() const;

 private:
  int damage_ = 0;
  int duration_ = 0;
};

#endif  