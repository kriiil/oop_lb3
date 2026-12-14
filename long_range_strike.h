#ifndef LONG_RANGE_STRIKE_H
#define LONG_RANGE_STRIKE_H
#define MAX_DISTANCE_STRIKE 3

#include <string>
#include "ability.h"

class LongRangeStrike: public IAbility{
    public:
      LongRangeStrike(int cost, int damage, int up, int burn_damage = 5, int burn_duration = 3); 
      bool Apply(Robot& robot, PlayingField& field, 
                int x, int y); 
      int GetEnergyApply() const override; 
      virtual std::string GetName() const override;
      bool RequiresCoord() const override;
      virtual bool Upgrade() override;
      int GetUpgradeCount() const override;
      private:
        int cost_;
        int damage_;
        int up_;
        int burn_damage_;     
        int burn_duration_;
        int upgrade_count_ = 0;
};

#endif