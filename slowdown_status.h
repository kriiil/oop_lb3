#ifndef SLOWDOWN_STATUS_H
#define SLOWDOWN_STATUS_H

#include <string>
#include "status.h"

class SlownDown: public IStatus{
    public:
      SlownDown(int duration = 1);
      std::string GetName() const override;
      int GetValue() const override; 
      void OnTurnEnd(Robot&) override;
      bool IsExpired() const override;
      bool Merge(const IStatus& other) override;
      int DamageOnShield(int outside_damage) override;
      int GetDamage() const override;
    private:
      int duration_ = 1;
};

#endif