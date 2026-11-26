#include <cmath>
#include <conio.h>
#include <algorithm>
#include "game_cycle.h"
#include "field_render.h"

GameCycle::GameCycle(PlayingField& board, Robot* player, std::vector<Robot*>& enemies, 
                    std::vector<Robot*>& friends,std::vector<IAbility*>& abilities_pool) 
    :game_board_(board), player_robot_(player),
    enemy_robots_(enemies), friendly_robots_(friends), 
    available_abilities_pool_(abilities_pool){}

void GameCycle::EnergyRegeneration(Robot* curr_robot){
    if (curr_robot == nullptr) return;
    int energy = curr_robot->GetEnergy();
    curr_robot->ChangeEnergy(energy + static_cast<int>(std::round(energy*0.2)));
}

char GameCycle::GetKeyPress() {
    return _getch();
}

int GameCycle::NumberOfLiveEnemies() const{
    int numbers_enemy = GetSizeEnemy();
    for (Robot* curr_enemy : enemy_robots_){
        if (curr_enemy->GetHealth() <= 0) numbers_enemy-=1;
    }
    return numbers_enemy;
}

int GameCycle::NumberOfLiveFriends() const{
    int numbers_friends = GetSizeFriends();
    for (Robot* curr_friend : friendly_robots_){
        if (curr_friend->GetHealth() <= 0) numbers_friends-=1;
    }
    return numbers_friends;
}

bool GameCycle::PlayerRobotCycle() {
    if (player_robot_ == nullptr || player_robot_->GetHealth() <= 0) {
      return false;
    }

    char press = GetKeyPress();
    int x_curr = player_robot_->GetX();
    int y_curr = player_robot_->GetY();
    bool res = false;

    if (press == 'Q' || press == 'q') {
      exit(0);
    } else if (press == 'E' || press == 'e') {
      return HandlePlayerAbilityAction();
    }else if (press == 'M' || press == 'm') {
      game_board_.ToggleRenderMode();
      return true;
    }

    if (!player_robot_->CanMove()) {
      player_robot_->ChangeSpeed(0);
      res = true;
    } else if (press == 'W' || press == 'w') {
      res = game_board_.MoveRobot(*player_robot_, x_curr, y_curr - 1);
    } else if (press == 'A' || press == 'a') {
      res = game_board_.MoveRobot(*player_robot_, x_curr - 1, y_curr);
    } else if (press == 'S' || press == 's') {
      res = game_board_.MoveRobot(*player_robot_, x_curr, y_curr + 1);
    } else if (press == 'D' || press == 'd') {
      res = game_board_.MoveRobot(*player_robot_, x_curr + 1, y_curr);
    }

    if (res) {
      int x = player_robot_->GetX();
      int y = player_robot_->GetY();
      game_board_.ChangeCellExplored(x, y);
      game_board_.ChangeCellVision(x, y, player_robot_->GetVisionDistance());
    }

    if (res && player_robot_->GetSpeed() == 0) {
      EnergyRegeneration(player_robot_);
      EnemyRobotCycle();
      FriendlyRobotCycle();

      player_robot_->ProcessTurnEnd();
      for (Robot* enemy : enemy_robots_) {
        if (enemy != nullptr && enemy->GetHealth() > 0) {
          enemy->ProcessTurnEnd();
          if (enemy->GetHealth() <= 0) {
            game_board_.KillRobotCoord(enemy->GetX(), enemy->GetY());
          }
        }
      }
      for (Robot* friend_bot : friendly_robots_) {
        if (friend_bot != nullptr && friend_bot->GetHealth() > 0) {
          friend_bot->ProcessTurnEnd();
          if (friend_bot->GetHealth() <= 0) {
            game_board_.KillRobotCoord(friend_bot->GetX(), friend_bot->GetY());
          }
        }
      }
      player_robot_->ChangeSpeed(player_robot_->GetMaxSpeed());
    }

    return true;
}

void GameCycle::EnemyRobotCycle(){
    for (Robot* curr_enemy : enemy_robots_){ 
        if (curr_enemy->GetHealth() == 0) continue;

      for (size_t i = 0; i < curr_enemy->GetAbilitiesCount(); ++i) {
      IAbility* ability = curr_enemy->GetAbility(i);
      if (ability == nullptr) continue;

      if (ability->GetName() == "Heal" &&
          curr_enemy->GetHealth() < curr_enemy->GetMaxHealth()) {
        while (curr_enemy->GetEnergy() >= ability->GetEnergyApply() &&
               curr_enemy->GetHealth() < curr_enemy->GetMaxHealth()) {
          curr_enemy->UseAbility(game_board_, curr_enemy->GetX(), curr_enemy->GetY(), i);
        }
      }
      if (ability->GetName() == "Teleport") {
        int dist = std::abs(player_robot_->GetX() - curr_enemy->GetX()) +
                   std::abs(player_robot_->GetY() - curr_enemy->GetY());
        if (dist > 3 && curr_enemy->GetEnergy() >= ability->GetEnergyApply()) {
          curr_enemy->UseAbility(game_board_, player_robot_->GetX(), player_robot_->GetY(), i);
        }
      }
    }

    if (!curr_enemy->CanMove()) {
      curr_enemy->ChangeSpeed(curr_enemy->GetMaxSpeed());
      continue;
    }

    while(curr_enemy->GetSpeed() > 0){
        int curr_x = curr_enemy->GetX();
        int curr_y = curr_enemy->GetY();
        bool result = false;
        bool attacked = false;

        int min_value[4] = {10000,10000,10000,10000};
        for (int step = 0; step < 4; step++){
            int new_x = curr_x + directions_[step][0];
            int new_y = curr_y + directions_[step][1];
            
            if (!IsValidCellForStep(new_x, new_y)) continue;
            const PlayingCell& cell = game_board_.GetCell(new_x, new_y);

            if (cell.GetRobotOnCell()!= nullptr && cell.GetRobotOnCell()->GetPlayer()){
                result = game_board_.MoveRobot(*curr_enemy, new_x,new_y);
                attacked = true;
                break;
            }

            int dist_to_player = abs(player_robot_->GetX() - new_x) + abs(player_robot_->GetY() - new_y); 
            min_value[step] = std::min(dist_to_player, min_value[step]);

            if (GetSizeFriends() > 0 && NumberOfLiveFriends() > 0){
                int dist_to_friends = GetMinDistanceToRobots(new_x, new_y, friendly_robots_);
                min_value[step] = std::min(min_value[step], dist_to_friends);}
        } 

        if (attacked) {
            if (!result) break;
            continue;
        } 

        int min_index = FindBestStep(min_value);
        if (min_index == -1) break; 

        result = game_board_.MoveRobot(*curr_enemy, curr_x + directions_[min_index][0],
                                          curr_y + directions_[min_index][1]);

        if (!result) break; 
    } curr_enemy->ChangeSpeed(curr_enemy->GetMaxSpeed());
  }
}

void GameCycle::FriendlyRobotCycle(){
    for (Robot* curr_friend : friendly_robots_){ 
        if (curr_friend->GetHealth() <= 0) continue;
    
    if (!curr_friend->CanMove()) {
      curr_friend->ChangeSpeed(curr_friend->GetMaxSpeed());
      continue;
    }

    while (curr_friend->GetSpeed() > 0){
        int curr_x = curr_friend->GetX();
        int curr_y = curr_friend->GetY();
        bool result = false; 
        bool action_made = false;

        int min_value[4] = {10000, 10000, 10000, 10000};
        for (int step = 0; step < 4; step++){
            int new_x = curr_x + directions_[step][0];
            int new_y = curr_y + directions_[step][1];
            
            if (!IsValidCellForStep(new_x, new_y)) continue;
            const PlayingCell& cell = game_board_.GetCell(new_x, new_y);
            
            Robot* robot_on_neighboring_cell = cell.GetRobotOnCell();
            if (robot_on_neighboring_cell != nullptr && robot_on_neighboring_cell->GetPlayer() &&
                robot_on_neighboring_cell->GetHealth() < robot_on_neighboring_cell->GetMaxHealth() &&
                !robot_on_neighboring_cell->GetAI()){
                result = game_board_.MoveRobot(*curr_friend, new_x, new_y);
                action_made = true; 
                break;
            } else if (robot_on_neighboring_cell != nullptr && !robot_on_neighboring_cell->GetPlayer()){
                result = game_board_.MoveRobot(*curr_friend, new_x, new_y);
                action_made = true; 
                break;
            }

            if (GetSizeEnemy() > 0 && NumberOfLiveEnemies() > 0){
                min_value[step] = GetMinDistanceToRobots(new_x, new_y, enemy_robots_);
            } else {
                min_value[step] = std::abs(player_robot_->GetX() - new_x) + std::abs(player_robot_->GetY() - new_y);
            }
        }

        if (action_made){
            if (!result) break;
            continue; 
        }

        int min_index = FindBestStep(min_value);
        if (min_index == -1) break; 

        result = game_board_.MoveRobot(*curr_friend, curr_x + directions_[min_index][0],
                                          curr_y + directions_[min_index][1]);

        if (!result) break; 
    } 
    curr_friend->ChangeSpeed(curr_friend->GetMaxSpeed());
    }
}

bool GameCycle::IsValidCellForStep(int x, int y) const {
    if (x < 0 || x >= game_board_.GetLenght() ||
        y < 0 || y >= game_board_.GetHeight()) {
        return false;
    }
    return game_board_.GetCell(x, y).IsGoodForStep();
}

int GameCycle::GetMinDistanceToRobots(int x, int y, const std::vector<Robot*>& curr_robots) const {
    int min_dist = 10000;
    for (Robot* curr : curr_robots) {
        if (curr == nullptr || curr->GetHealth() <= 0) continue;
        int dist = std::abs(curr->GetX() - x) + std::abs(curr->GetY() - y);
        min_dist = std::min(min_dist, dist);
    }
    return min_dist;
}

int GameCycle::FindBestStep(const int min_value[4]) const{
    int min_index = -1; 
    int curr_min = 10000;
    for (int value = 0; value < 4; value++){
        if (min_value[value] < curr_min) {
            min_index = value;
            curr_min = min_value[value];
        }
    } return min_index;        
}

bool GameCycle::HandlePlayerAbilityAction() { 
  if (player_robot_ == nullptr || !player_robot_->HasAbility()) {
    return false;
  }

  size_t ability_index = 0;
  size_t count = player_robot_->GetAbilitiesCount();

  if (count > 1) {
    FieldRender render;
    render.DrawAbilityCastSelection(*player_robot_);

    char key = GetKeyPress();
    if (key >= '1' && key <= '4') {
      size_t chosen_index = key - '1';
      if (chosen_index < count) {
        ability_index = chosen_index;
      } else {
        return false;
      }
    } else {
      return false;
    }
  }

  IAbility* ability = player_robot_->GetAbility(ability_index);
  if (ability == nullptr || player_robot_->GetEnergy() < ability->GetEnergyApply()) {
    return false;
  }

  int x = 0; 
  int y = 0;

  if (ability->RequiresCoord()) {
    char curr_key = GetKeyPress();
    if (curr_key == 'W' || curr_key == 'w') { 
      x = 0;
      y = -1;
    } else if (curr_key == 'S' || curr_key == 's') {
      x = 0;
      y = 1;
    } else if (curr_key == 'A' || curr_key == 'a') {
      x = -1; 
      y = 0;
    } else if (curr_key == 'D' || curr_key == 'd') {
      x = 1; 
      y = 0;
    } else { 
      return false; 
    }
  }

  bool success = player_robot_->UseAbility(game_board_, x, y, ability_index); 
  if (success) {
    int px = player_robot_->GetX();
    int py = player_robot_->GetY();
    game_board_.ChangeCellExplored(px, py);
    game_board_.ChangeCellVision(px, py, player_robot_->GetVisionDistance());
  }
  return success;
}

void GameCycle::ChooseInitialPlayerAbility() {
  if (player_robot_ == nullptr || available_abilities_pool_.empty()) return;

  FieldRender render;
  render.DrawStartAbilityMenu();

  size_t selected_index = available_abilities_pool_.size();
  while (selected_index >= available_abilities_pool_.size()) {
    char key = GetKeyPress();
    if (key >= '1' && key <= '9') {
      size_t index = key - '1';
      if (index < available_abilities_pool_.size()) {
        selected_index = index;
      }
    }
  }

  player_robot_->AddAbility(available_abilities_pool_[selected_index]);
}

void GameCycle::ProcessLevelUp(int health_bonus, int attack_bonus, int energy_bonus) {
if (player_robot_ == nullptr) return;

  player_robot_->ApplyRankStatsUpgrade(health_bonus, attack_bonus, energy_bonus);

  FieldRender render;
  bool can_learn_new = (player_robot_->GetAbilitiesCount() < available_abilities_pool_.size());
  render.DrawLevelUpMenu(can_learn_new);

  char choice = '2';
  if (can_learn_new) {
    choice = GetKeyPress(); 
    while (choice != '1' && choice != '2') {
      choice = GetKeyPress(); 
    }
  } else {
    GetKeyPress(); 
  }

  if (choice == '1') {
    std::vector<IAbility*> unlearned;
    for (IAbility* ability : available_abilities_pool_) {
      if (ability != nullptr && !player_robot_->HasAbility(ability->GetName())) {
        unlearned.push_back(ability);
      }
    }

    if (!unlearned.empty()) {
      render.DrawAvailableAbilities(unlearned);
      size_t selected = unlearned.size();
      while (selected >= unlearned.size()) {
        char key = GetKeyPress();
        if (key >= '1' && key <= '9') {
          size_t index = key - '1';
          if (index < unlearned.size()) {
            selected = index;
          }
        }
      }
      player_robot_->AddAbility(unlearned[selected]);
    }
  } else {
    render.DrawCurrentAbilities(*player_robot_);
    size_t count = player_robot_->GetAbilitiesCount();
    if (count == 0) return;

    size_t selected = count;
    while (selected >= count) {
      char key = GetKeyPress();
      if (key >= '1' && key <= '9') {
        size_t index = key - '1';
        if (index < count) {
          selected = index;
        }
      }
    }
    
    IAbility* ability_to_upgrade = player_robot_->GetAbility(selected);
    if (ability_to_upgrade != nullptr) {
      ability_to_upgrade->Upgrade();
    }
  }
}

int GameCycle::GetSizeEnemy() const{
    return enemy_robots_.size();
}

int GameCycle::GetSizeFriends() const{
    return friendly_robots_.size();
}

Robot& GameCycle::GetEnemy(int index) const{
    return *enemy_robots_[index];
}

Robot& GameCycle::GetFriend(int index) const{
    return *friendly_robots_[index];
}