#ifndef ROBOT_H
#define ROBOT_H

#include <stdexcept>
#include <vector>
#include <string>

class IAbility;
class IStatus;
class PlayingField;

class Robot{ 
    public: 
      Robot(int health, int max_health, int attack, 
    int energy, int max_energy, int quantity_for_next_rank, bool is_player,
    bool is_ai, int speed, int max_speed, int vision_distance);
      ~Robot();
      void ClearStatuses(); 

      void ChangeHealth(int new_health);
      void ChangeMaxHealth(int new_max_health);
      void ChangeAttack(int new_attack);
      void ChangeEnergy(int new_energy);
      void  ChangeMaxEnergy(int new_max_energy);
      void ChangeQuantityForNextRank(int new_quantity);
      void ChangePosition(int new_x, int new_y);
      void ChangeSpeed(int new_speed);
      void ChangeMaxSpeed(int new_max_speed);
      void ChangeVisionDistance(int new_vision_distance);
      void ClearAbilities();
      void ChangeRank(int new_rank);
      void ChangeExperience(int new_exp);

      void InterplayWithOtherRobot(int num_damage, Robot* target);


      void AddAbility(IAbility* ability);
      bool HasAbility(const std::string& name) const;
      bool HasAbility() const;
      size_t GetAbilitiesCount() const;
      IAbility* GetAbility(size_t index) const;
      bool UseAbility(PlayingField& field, int x = 0, int y = 0, size_t index = 0);

      bool AddExperience(int exp);
      void ApplyRankStatsUpgrade(int health_bonus, int attack_bonus, 
                                  int energy_bonus);
      
      void ApplyStatus(IStatus* new_status);
      void TakeDamage(int incoming_damage);
      void ProcessTurnEnd();
      bool CanMove() const;
      bool CheckAndTriggerOverload();


      int GetX() const;
      int GetY() const;
      int GetAttack() const;
      int GetHealth() const; 
      int GetEnergy() const; 
      bool GetPlayer() const;
      bool GetAI() const;
      int GetSpeed() const;
      int GetMaxSpeed() const;
      int GetVisionDistance() const;
      int GetMaxHealth() const;
      int GetMaxEnergy() const;
      int GetRank() const;
      int GetExperience() const; 
      int GetQuantityForNextRank() const;
      const std::vector<IStatus*>& GetStatuses() const;

    private: 
      int health_ = 0; 
      int max_health_ = 0; 
      int attack_ = 0;
      int energy_ = 0; 
      int max_energy_ = 0; 
      int quantity_for_next_rank_ = 0;
      bool is_player_ = false;
      bool is_ai_ = false;
      int x_ = 0;
      int y_ = 0;
      int speed_ = 0;
      int max_speed_ = 0;
      int vision_distance_ = 0;
      std::vector <IAbility*> abilities_;
      int rank_ = 1;
      int experience_ = 0; 
      std::vector <IStatus*> statuses_;

      void CheckNegative(int value) const;
      void ClearExpiredStatuses();
      };

#endif