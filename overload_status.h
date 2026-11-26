#ifndef OVERLOAD_STATUS_H
#define OVERLOAD_STATUS_H

#include <string>
#include "status.h"

class Overload: public IStatus{
    public:
      Overload() = default ;
      std::string GetName() const override;
      int GetValue() const override; 
      void OnTurnEnd(Robot&) override;
      bool IsExpired() const override;
      bool Merge(const IStatus& other) override;
      int DamageOnShield(int outside_damage) override;
      int GetDamage() const override;
      bool Block();
    private:
      bool is_active_ = true;
};

#endif