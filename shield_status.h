#ifndef SHIELD_STATUS_H
#define SHIELD_STATUS_H

#include <string>
#include "status.h"

class Shield: public IStatus{
    public: 
      Shield(int shield_amount);
      std::string GetName() const override;
      int GetValue() const override;
      void OnTurnEnd(Robot&) override;
      bool IsExpired() const override;
      bool Merge(const IStatus& other) override;
      int DamageOnShield(int outside_damage) override;
      int GetDamage() const override;
    private: 
      int shield_amount_ = 0; 
};

#endif