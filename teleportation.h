#ifndef TELEPORTATION_H
#define TELEPORTATION_H
#define MAX_DISTANCE 5
#define MIN_COST 5

#include <string>
#include "ability.h"

class TeleportationAbility: public IAbility{
    public: 
      TeleportationAbility(int cost, int up);
      bool Apply(Robot& robot, PlayingField& field, 
                int x, int y);
      int GetEnergyApply() const override; 
      virtual std::string GetName() const override;
      bool RequiresCoord() const override;
      virtual bool Upgrade() override;
      int GetUpgradeCount() const override;
    private: 
      int cost_;
      int up_;
      int upgrade_count_ = 0;
};

#endif