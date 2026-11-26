#include "test_level.h"
#include <random>
#include "shield_status.h"
#include "burn_status.h"
#include "slowdown_status.h"
#include "overload_status.h"

#include <iostream>
#include <random>

void TestLevel::MakeTestPlayingField() {
  board_game_.ChangeCellGoodForStep(5, 0, false);
  board_game_.ChangeCellGoodForStep(0, 2, false);
  board_game_.ChangeCellGoodForStep(2, 2, false);
  board_game_.ChangeCellGoodForStep(1, 4, false);
  board_game_.ChangeCellGoodForStep(5, 5, false);
  board_game_.ChangeCellGoodForStep(3, 6, false);
  board_game_.ChangeCellGoodForStep(1, 7, false);

  factory_.MakeFactory(board_game_);

  enemies_storage_.reserve(board_game_.GetLenght() * board_game_.GetHeight());
  for (int i = 0; i < 3; ++i) {
    enemies_storage_.push_back(Robot(50, 50, 7, 50, 50, 140, false, true, 1, 1, 1));
  }
  enemies_ = {&enemies_storage_[0], &enemies_storage_[1], &enemies_storage_[2]};

  enemies_[0]->ChangePosition(4, 1);
  board_game_.MoveRobot(*enemies_[0], 4, 1);

  enemies_[1]->ChangePosition(3, 3);
  board_game_.MoveRobot(*enemies_[1], 3, 3);

  enemies_[2]->ChangePosition(2, 6);
  board_game_.MoveRobot(*enemies_[2], 2, 6);

  friends_storage_.reserve(2);
  for (int i = 0; i < 2; ++i) {
    friends_storage_.push_back(Robot(50, 50, 5, 50, 50, 140, true, true, 1, 1, 1));
  }
  friends_ = {&friends_storage_[0], &friends_storage_[1]};

  friends_[0]->ChangePosition(3, 0);
  board_game_.MoveRobot(*friends_[0], 3, 0);

  friends_[1]->ChangePosition(0, 3);
  board_game_.MoveRobot(*friends_[1], 0, 3);

  board_game_.MoveRobot(playing_robot_, 0, 0);
  playing_robot_.ChangeSpeed(playing_robot_.GetMaxSpeed());

  board_game_.ChangeCellExplored(playing_robot_.GetX(), playing_robot_.GetY());
  board_game_.ChangeCellVision(playing_robot_.GetX(), playing_robot_.GetY(), playing_robot_.GetVisionDistance());

  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<int> chance_dist(0, 99);
  std::uniform_int_distribution<int> type_dist(0, 3);

  for (int y = 0; y < board_game_.GetHeight(); ++y) {
    for (int x = 0; x < board_game_.GetLenght(); ++x) {
      PlayingCell& cell = const_cast<PlayingCell&>(board_game_.GetCell(x, y));
      if (!cell.IsGoodForStep() || !cell.IsFree() || cell.GetFactoryPart() > 0) {
        continue;
      }

      int roll = chance_dist(gen);
      int count = 0;
      if (roll >= 90) {
        count = 2;  
      } else if (roll >= 65) {
        count = 1;  
      }

      for (int i = 0; i < count; ++i) {
        int type = type_dist(gen);
        IStatus* new_st = nullptr;

        if (type == 0) {
          new_st = new SlownDown(1);
        } else if (type == 1) {
          new_st = new Burn(5, 3);
        } else if (type == 2) {
          new_st = new Overload();
        } else if (type == 3) {
          new_st = new Shield(20);
        }
        cell.AddStatus(new_st);
      }
    }
  }
}

void TestLevel::AssignEnemyAbilities() {
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<int> dist(0, 1);

  for (Robot* enemy : enemies_) {
    if (enemy == nullptr) continue;
    if (!enemy->HasAbility()) {
      if (dist(gen) == 0) {
        enemy->AddAbility(&enemy_heal_);
      } else {
        enemy->AddAbility(&enemy_teleport_);
      }
    }
  }
}

void TestLevel::GoToPlay() {
  MakeTestPlayingField();
  AssignEnemyAbilities();

  FieldRender render_field;
  GameCycle cycle_game(board_game_, &playing_robot_, enemies_, friends_, all_player_abilities_);

  cycle_game.ChooseInitialPlayerAbility();

  std::cout << "Game controls: W, A, S, D.\n"; 
  std::cout << "For exit press Q.\n";

  while (playing_robot_.GetHealth() > 0 && cycle_game.NumberOfLiveEnemies() > 0) {
    render_field.ClearConsole();
    render_field.Render(board_game_);
    render_field.AdditionalInfo(playing_robot_, cycle_game);

    int enemies_before = cycle_game.NumberOfLiveEnemies();

    bool res_cycle = cycle_game.PlayerRobotCycle();

    if (res_cycle) {
      int enemies_after = cycle_game.NumberOfLiveEnemies();
      if (enemies_after < enemies_before) {
        int killed = enemies_before - enemies_after;
        if (playing_robot_.AddExperience(50 * killed)) {

          cycle_game.ProcessLevelUp(15, 3, 10);
        }
      }
    }

    if (playing_robot_.GetSpeed() == playing_robot_.GetMaxSpeed() && res_cycle) {
      factory_.OnTurn(board_game_, enemies_, enemies_storage_);
      AssignEnemyAbilities();
    }
  }
}