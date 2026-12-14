#ifndef GAME_MENU_H
#define GAME_MENU_H

#include <iostream>
#include <string>
#include <vector>

#include "field_render.h"
#include "game.h"
#include "save_data.h"
#include "save_system.h"

class GameMenu {
  public:
    void Start();

  private:
    const int kRankHealthBonus = 15;
    const int kRankAttackBonus = 3;
    const int kRankEnergyBonus = 10;
    const std::string kSaveFilePath = "save.txt";

    FieldRender<false> render_;
    FieldRender<true> file_render_;
    bool use_file_visual_ = false;
    InputSystem input_;
    SaveSystem save_system_;
    void RenderField(const PlayingField& field) const;

    bool CanLoadModeLevel(const GameSaveData& data) const;
    void RunLoadedGame(GameSaveData data);

    template <typename Strategy>
    bool RunGame(Game<Strategy>& game, const std::string& mode_name,
                  bool is_loaded, GameSaveData& next_load_data);

    template <typename Strategy>
    void HandleInitialAbility(Game<Strategy>& game);

    template <typename Strategy>
    void HandleAbilityCast(Game<Strategy>& game, bool& level_up);

    template <typename Strategy>
    void HandleLevelUp(Game<Strategy>& game);
};

template <typename Strategy>
bool GameMenu::RunGame(Game<Strategy>& game, const std::string& mode_name,
                       bool is_loaded, GameSaveData& next_load_data) {
  if (!is_loaded) {
    if (!game.InitializationLevel()) return false;
    HandleInitialAbility(game);
  }

  while (game.IsPlayerAlive()) {
    render_.ClearConsole();
    RenderField(game.GetField());
    render_.AdditionalInfo(game.GetPlayer(), game.GetGameCycle());

    Command cmd = input_.GetKey();
    if (cmd == Command::Quit) break;

    if (cmd == Command::Save) {
      GameSaveData snapshot = game.ExportState(mode_name);
      if (save_system_.SaveToFile(kSaveFilePath, snapshot)) {
        std::cout << "\nПрогресс сохранен. Нажите любую клавишу...";
      } else {
        std::cout << "\nОшибка сохранения игры. Нажмите на любую клавишу...";
      }
      input_.GetRawKey();
      continue;
    }

    if (cmd == Command::Load) {
      GameSaveData loaded_data;
      if (!save_system_.LoadFromFile(kSaveFilePath, loaded_data) ||
          !CanLoadModeLevel(loaded_data)) {
        std::cout << "\nОШибка: неверный файл или проблема с загрузкой.Нажите любую клавишу...";
        input_.GetRawKey();
        continue;
      }

      if (loaded_data.mode != mode_name) {
        next_load_data = loaded_data;
        return true;
      }

      if (!game.ImportState(loaded_data)) {
        std::cout << "\nОШибка восстановления. Нажите любую клавишу...";
        input_.GetRawKey();
        continue;
      }

      std::cout << "\nИгра загружена. Нажите любую клавишу...";
      input_.GetRawKey();
      continue;
    }

    bool leveled_up = false;
    if (cmd == Command::UseAbility) {
      HandleAbilityCast(game, leveled_up);
    } else {
      if (!game.ActionInLevel(cmd, leveled_up)) break;
    }

    if (leveled_up && game.IsPlayerAlive()) {
      HandleLevelUp(game);
    }

    if (game.IsLevelComplited()) {
      if (!game.TransitionToNextLevel()) {
        render_.DrawEndLevel(game.IsPlayerAlive());
        input_.GetRawKey();
        break;
      }
    }
  }

  render_.ClearConsole();
  RenderField(game.GetField());
  render_.AdditionalInfo(game.GetPlayer(), game.GetGameCycle());
  if (!game.IsPlayerAlive()) {
    render_.DrawEndLevel(false);
    input_.GetRawKey();
  }
  return false;
}

template <typename Strategy>
void GameMenu::HandleInitialAbility(Game<Strategy>& game) {
  size_t pool_size = game.GetAbilitiesPoolSize();
  if (pool_size == 0) return;

  render_.ClearConsole();
  render_.DrawStartAbilityMenu();

  size_t selected_index = pool_size;
  while (selected_index >= pool_size) {
    char key = input_.GetRawKey();
    if (key >= '1' && key <= '4') {
      size_t index = static_cast<size_t>(key - '1');
      if (index < pool_size) {
        selected_index = index;
      }
    }
  }

  game.ChooseInitialPlayerAbility(selected_index);
}

template <typename Strategy>
void GameMenu::HandleAbilityCast(Game<Strategy>& game, bool& level_up) {
  const Robot& player = game.GetPlayer();
  if (!player.HasAbility()) return;

  size_t ability_index = 0;
  size_t count = player.GetAbilitiesCount();

  if (count > 1) {
    render_.DrawAbilityCastSelection(player);
    char key = input_.GetRawKey();
    if (key >= '1' && key <= '4') {
      size_t chosen = static_cast<size_t>(key - '1');
      if (chosen < count) {
        ability_index = chosen;
      } else {
        return;
      }
    } else {
      return;
    }
  }

  IAbility* ability = player.GetAbility(ability_index);
  if (ability == nullptr || player.GetEnergy() < ability->GetEnergyApply()) {
    return;
  }

  int x = 0;
  int y = 0;

  if (ability->RequiresCoord()) {
    Command cmd = input_.GetKey();
    if (cmd == Command::MoveUp) {
      y = -1;
    }else if (cmd == Command::MoveDown) {
      y = 1;
    }else if (cmd == Command::MoveLeft) {
      x = -1;
    }else if (cmd == Command::MoveRight) {
      x = 1;
    }else {
      return;
    }
  }

  game.UsePlayerAbility(ability_index, x, y, level_up);
}

template <typename Strategy>
void GameMenu::HandleLevelUp(Game<Strategy>& game) {
  game.ApplyRankStats(kRankHealthBonus, kRankAttackBonus, kRankEnergyBonus);

  std::vector<IAbility*> unlearned = game.GetUnlearnedAbilities();
  bool can_learn_new = !unlearned.empty();
  render_.DrawLevelUpMenu(can_learn_new);

  char choice = '2';
  if (can_learn_new) {
    choice = input_.GetRawKey();
    while (choice != '1' && choice != '2') {
      choice = input_.GetRawKey();
    }
  } else {
    input_.GetRawKey();
  }

  if (choice == '1') {
    render_.DrawAvailableAbilities(unlearned);
    size_t selected = unlearned.size();
    while (selected >= unlearned.size()) {
      char key = input_.GetRawKey();
      if (key >= '1' && key <= '9') {
        size_t index = static_cast<size_t>(key - '1');
        if (index < unlearned.size()) {
          selected = index;
        }
      }
    }
    game.LearnNewAbility(unlearned[selected]);
  } else {
    const Robot& player = game.GetPlayer();
    size_t count = player.GetAbilitiesCount();
    if (count == 0) return;

    render_.DrawCurrentAbilities(player);
    size_t selected = count;
    while (selected >= count) {
      char key = input_.GetRawKey();
      if (key >= '1' && key <= '9') {
        size_t index = static_cast<size_t>(key - '1');
        if (index < count) {
          selected = index;
        }
      }
    }
    game.UpgradePlayerAbility(selected);
  }
}


#endif