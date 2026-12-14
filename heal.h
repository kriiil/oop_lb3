#ifndef HEAL_H
#define HEAL_H

#include <string>
#include "ability.h"

class HealAbility: public IAbility{
    public: 
      HealAbility(int heal_amount, int cost, int up);
      bool Apply(Robot& robot, PlayingField& field, 
                int x, int y); 
      int GetEnergyApply() const override; 
      virtual std::string GetName() const override;
      bool RequiresCoord() const override;
      virtual bool Upgrade() override;
      int GetUpgradeCount() const override;
    private:
      int heal_amount_; 
      int cost_; 
      int up_;
      int upgrade_count_ = 0;
};

#endif