#ifndef STATUS_H
#define STATUS_H

#include <string>
class Robot;


class IStatus{
    public:
    virtual ~IStatus() = default;

    virtual std::string GetName() const = 0;
    virtual void OnTurnEnd(Robot& ) = 0;
    virtual bool IsExpired() const = 0; 
    virtual bool Merge(const IStatus& other) = 0;
    virtual int GetValue() const = 0;
    virtual int DamageOnShield(int outside_damage) = 0;
    virtual int GetDamage() const=0;
};

#endif 