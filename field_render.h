#ifndef FIELD_RENDER_H
#define FIELD_RENDER_H
#include "playing_field.h"
#include "robot.h"
class GameCycle;
class IAbility;

class FieldRender{
    public: 
        void Render(const PlayingField& board_game) const;
        void AdditionalInfo(const Robot& plaing_robot,const GameCycle& curr_cycle) const;
        void ClearConsole() const;
        void DrawLevelUpMenu(bool can_learn_new) const;
        void DrawAvailableAbilities(const std::vector<IAbility*>& abilities) const;
        void DrawCurrentAbilities(const Robot& robot) const;
        void DrawStartAbilityMenu() const;
        void DrawAbilityCastSelection(const Robot& robot) const;
  
    private:
        void DrawCurr() const;
        void DrawFloor(int lenght) const;
        std::string StringPattern(int curr_value, int max_value, int bar_lenght) const;
        void DrawFactory(int factory_part) const;
};

#endif