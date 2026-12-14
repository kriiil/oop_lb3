#include <stdexcept>
#include "robot.h"
#include "ability.h" 
#include "status.h"       
#include "playing_field.h"

Robot::Robot(int health, int max_health, int attack, 
            int energy, int max_energy, int quantity_for_next_rank, bool is_player,
            bool is_ai, int speed, int max_speed, int vision_distance) : is_player_(is_player),
            is_ai_(is_ai){ 
    ChangeMaxEnergy(max_energy);
    ChangeMaxHealth(max_health);
    ChangeHealth(health);
    ChangeEnergy(energy);
    ChangeAttack(attack);
    ChangeQuantityForNextRank(quantity_for_next_rank);
    ChangeSpeed(speed);
    ChangeMaxSpeed(max_speed);
    ChangeVisionDistance(vision_distance);
}

Robot::~Robot() {
  for (IStatus* status : statuses_) {
    delete status;
  }
  statuses_.clear();

  abilities_.clear();
}

void Robot::ClearStatuses(){
    for (IStatus* status : statuses_) {
    delete status;
  }
  statuses_.clear();
}

void Robot::ChangeHealth(int new_health){
    if (new_health >= 0 && new_health <= max_health_){
        health_ = new_health; 
    } else if (new_health < 0){
        health_ = 0;
    } else if (new_health > max_health_){
        health_ = max_health_;
    }
}

void Robot::ChangeMaxHealth(int new_max_health){
    CheckNegative(new_max_health);
    max_health_ = new_max_health;
    ChangeHealth(health_);
}

void Robot::ChangeAttack(int new_attack){
    CheckNegative(new_attack);
    attack_ = new_attack;
}

void Robot::ChangeEnergy(int new_energy){
    if (new_energy >= 0  && new_energy <= max_energy_){
        energy_ = new_energy;
    } else if (new_energy < 0){
        energy_ = 0;
    } else if ( new_energy > max_energy_){
        energy_ = max_energy_; 
    }
}

void  Robot::ChangeMaxEnergy(int new_max_energy){
    CheckNegative(new_max_energy);
    max_energy_ = new_max_energy;
    ChangeEnergy(energy_);
}

void Robot::ChangeQuantityForNextRank(int new_quantity){
    CheckNegative(new_quantity);
    quantity_for_next_rank_ = new_quantity;
}

void Robot::ChangePosition(int new_x, int new_y){
    x_ = new_x; 
    y_ = new_y; 
}

void Robot::ChangeSpeed(int new_speed){
    if (new_speed <= 0 ) speed_ = 0;
    else speed_ = new_speed;
}

void Robot::ChangeMaxSpeed(int new_max_speed){
    if (new_max_speed >= 0 ) max_speed_ = new_max_speed;
}

void Robot::ChangeVisionDistance(int new_vision_distance){
    CheckNegative(new_vision_distance); 
    vision_distance_ = new_vision_distance;
}

void Robot::ClearAbilities(){
  abilities_.clear();
}
void Robot::ChangeRank(int new_rank){
    CheckNegative(new_rank);
    rank_ = new_rank; 
    
}
void Robot::ChangeExperience(int new_exp){
    CheckNegative(new_exp);
    experience_ = new_exp; 
}

void Robot::InterplayWithOtherRobot(int num_damage, Robot* curr){
    if (curr == nullptr) return;

    if (is_player_ && curr->is_player_){
        curr->ChangeHealth(curr->GetHealth() + num_damage);
    } else if (is_player_ != curr->is_player_) {
        curr->TakeDamage(num_damage);
    }
}

bool Robot::HasAbility(const std::string& name) const{
    for (const IAbility* ability : abilities_){
        if (ability != nullptr && ability->GetName() == name){
            return true;
        }
    } return false; 
}

bool Robot::HasAbility() const {
    return !abilities_.empty();
}

void Robot::AddAbility(IAbility* ability) {
    if (ability == nullptr) return;
    if (!HasAbility(ability->GetName())) {
        abilities_.push_back(ability);
    }
}

IAbility* Robot::GetAbility(size_t index) const {
    if (index >= abilities_.size()) {
        return nullptr;
    }
    return abilities_[index];
}

bool Robot::UseAbility(PlayingField& field, int x, int y, size_t index) {
    if (CheckAndTriggerOverload()) {
    return false;
  }
    if (index >= abilities_.size() || abilities_[index] == nullptr) {
        return false;
    }
    return abilities_[index]->Apply(*this, field, x, y);
}

size_t Robot::GetAbilitiesCount() const {
    return abilities_.size();
}

bool Robot::AddExperience(int exp){
    if (exp <= 0) return false; 
    experience_ += exp; 
    if (experience_ >= quantity_for_next_rank_){
        experience_ -= quantity_for_next_rank_; 
        ++rank_; 
        return true;
    } return false; 
}

void Robot::ApplyRankStatsUpgrade(int health_bonus, int attack_bonus, 
                                  int energy_bonus){
    ChangeMaxHealth(max_health_ + health_bonus); 
    ChangeAttack (attack_ + attack_bonus); 
    ChangeMaxEnergy(max_energy_ + energy_bonus); 
}

void Robot::ApplyStatus(IStatus* new_status) {
  if (new_status == nullptr) return;
  for (IStatus* status : statuses_) {
    if (status != nullptr && status->Merge(*new_status)) {
      delete new_status;
      return;
    }
  }
  statuses_.push_back(new_status);
}

void Robot::TakeDamage(int incoming_damage) {
  if (incoming_damage <= 0) {
    return;
  }
  for (IStatus* status : statuses_) {
    if (status != nullptr) {
      incoming_damage = status->DamageOnShield(incoming_damage);
    }
  }
  if (incoming_damage > 0) {
    ChangeHealth(GetHealth() - incoming_damage);
  }
  ClearExpiredStatuses();
}

void Robot::ProcessTurnEnd() {
  for (IStatus* status : statuses_) {
    if (status != nullptr) {
      status->OnTurnEnd(*this);
    }
  }
  ClearExpiredStatuses();
}

bool Robot::CanMove() const {
  for (const IStatus* status : statuses_) {
    if (status != nullptr && status->GetName() == "Slowdown") {
      return false;
    }
  }
  return true;
}

bool Robot::CheckAndTriggerOverload() {
    for (auto it = statuses_.begin(); it != statuses_.end(); ++it) {
    if (*it != nullptr && (*it)->GetName() == "Overload") {
      delete *it;
      statuses_.erase(it);
      return true;
    }
  }
  return false; 
}

void Robot::ClearExpiredStatuses() {
  size_t i = 0;
  while (i < statuses_.size()) {
    if (statuses_[i] != nullptr && statuses_[i]->IsExpired()) {
      delete statuses_[i];
      statuses_.erase(statuses_.begin() + i);
    } else {
      ++i;
    }
  }
}

int Robot::GetX() const { return x_; }
int Robot::GetY() const { return y_; }
int Robot::GetAttack() const { return attack_; }
int Robot::GetHealth() const { return health_;} 
int Robot::GetEnergy() const {return energy_; } 
bool Robot::GetPlayer() const {return is_player_; }
bool Robot::GetAI() const {return is_ai_; }
int Robot::GetSpeed() const { return speed_; }
int Robot::GetMaxSpeed() const {return max_speed_;}
int Robot::GetVisionDistance() const {return vision_distance_;}
int Robot::GetMaxHealth() const {return max_health_; }
int Robot::GetMaxEnergy() const {return max_energy_; }
int Robot::GetRank() const { return rank_; }
int Robot::GetExperience() const { return experience_; }
int Robot::GetQuantityForNextRank() const { return quantity_for_next_rank_; }
const std::vector<IStatus*>& Robot::GetStatuses() const {
  return statuses_;
}


void Robot::CheckNegative(int value) const{
    if (value < 0){
        throw std::invalid_argument("Robot: The value cannot be negative.");
    }
}

