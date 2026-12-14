#ifndef ABILITY_H
#define ABILITY_H
#include <string>

class Robot; 
class PlayingField; 

class IAbility{
  public: 
    virtual ~IAbility() = default; 
    virtual bool Apply(Robot& robot, PlayingField& field, 
                        int x, int y) = 0;
    virtual int GetEnergyApply() const = 0;
    virtual std::string GetName() const = 0;
    virtual bool RequiresCoord() const = 0;
    virtual bool Upgrade() = 0;
    virtual int GetUpgradeCount() const = 0;
};

#endif