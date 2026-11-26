#ifndef GAME_CYCLE_H
#define GAME_CYCLE_H

#include <vector>
#include "playing_field.h"
#include "ability.h"

class GameCycle{
  public:
    GameCycle(PlayingField& board, Robot* player, std::vector<Robot*>& enemies, 
              std::vector<Robot*>& friends, std::vector<IAbility*>& abilities_pool);
    
    bool PlayerRobotCycle();
    int NumberOfLiveEnemies() const;
    int NumberOfLiveFriends() const;

    int GetSizeEnemy() const;
    int GetSizeFriends() const;
    Robot& GetEnemy(int index) const;
    Robot& GetFriend(int index) const;
    void ChooseInitialPlayerAbility();
    void ProcessLevelUp(int health_bonus, int attack_bonus, int energy_bonus);

  private:
    PlayingField& game_board_;
    Robot* player_robot_ = nullptr; 
    std::vector<Robot*>& enemy_robots_;
    std::vector<Robot*>& friendly_robots_;
    int directions_[4][2] = {{1,0}, {-1,0},{0,1},{0,-1}};
    std::vector<IAbility*>& available_abilities_pool_;

    void EnemyRobotCycle();
    void FriendlyRobotCycle();
    void EnergyRegeneration(Robot* curr_robot);
    bool IsValidCellForStep(int x, int y) const;
    int GetMinDistanceToRobots(int x, int y, const std::vector<Robot*>& targets) const;
    int FindBestStep(const int value[4]) const;
    char GetKeyPress();
    bool HandlePlayerAbilityAction();

};

#endif