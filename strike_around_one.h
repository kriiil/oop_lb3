#ifndef STRIKE_AROUND_ONE_H
#define STRIKE_AROUND_ONE_H

#include <string>
#include "ability.h" 

class StrikeAroundOne: public IAbility{
    public:
      StrikeAroundOne(int damage, int cost, int up);
      bool Apply(Robot& robot, PlayingField& field, 
                int x, int y);
      int GetEnergyApply() const override;
      virtual std::string GetName() const override;
      bool RequiresCoord() const override;
      virtual bool Upgrade() override;
      int GetUpgradeCount() const override;
    private:
      int damage_;
      int cost_;
      int up_;
      int distance_ = 1;
      int upgrade_count_ = 0;
};

#endif