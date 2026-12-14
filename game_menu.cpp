#include "game_menu.h"

#include <iostream>

#include "endless_level_generator.h"
#include "file_level_generator.h"
#include "random_level_generator.h"

bool GameMenu::CanLoadModeLevel(const GameSaveData& data) const {
  if (data.mode == "ENDLESS") {
    EndlessLevel gen;
    return gen.HasLevel(data.level);
  }
  if (data.mode == "RANDOM") {
    RandomLevel<3> gen;
    return gen.HasLevel(data.level);
  }
  if (data.mode == "FILE") {
    FileLevel gen;
    return gen.HasLevel(data.level);
  }
  return false;
}

void GameMenu::RunLoadedGame(GameSaveData data) {
  bool has_next = true;
  while (has_next) {
    has_next = false;
    GameSaveData next_data;
    if (data.mode == "ENDLESS") {
      Game<EndlessLevel> game;
      if (!game.ImportState(data)) return;
      has_next = RunGame(game, "ENDLESS", true, next_data);
    }else if (data.mode == "RANDOM") {
      Game<RandomLevel<3>> game;
      if (!game.ImportState(data)) return;
      has_next = RunGame(game, "RANDOM", true, next_data);
    }else if (data.mode == "FILE") {
      Game<FileLevel> game;
      if (!game.ImportState(data)) return;
      has_next = RunGame(game, "FILE", true, next_data);
    }
    if (has_next) {
      data = next_data;
    }
  }
}

void GameMenu::Start() {
  if (!input_.LoadConfig("controls.txt")) {
    std::cout << "Нажмите любую клавишу для продолжения...";
    input_.GetRawKey();
  }

  bool is_running = true;
  while (is_running) {
    render_.ClearConsole();
    render_.DrawFirst(use_file_visual_);
    char choice = input_.GetRawKey();

    switch (choice) {
      case '0': {
        is_running = false;
        break;
      }
      case '1': {
        Game<EndlessLevel> game;
        GameSaveData next_data;
        if (RunGame(game, "ENDLESS", false, next_data)) {
          RunLoadedGame(next_data);
        }
        break;
      }
      case '2': {
        Game<RandomLevel<3>> game;
        GameSaveData next_data;
        if (RunGame(game, "RANDOM", false, next_data)) {
          RunLoadedGame(next_data);
        }
        break;
      }
      case '3': {
        Game<FileLevel> game;
        GameSaveData next_data;
        if (RunGame(game, "FILE", false, next_data)) {
          RunLoadedGame(next_data);
        }
        break;
      }
      case '4': {
        GameSaveData loaded_data;
        if (!save_system_.LoadFromFile(kSaveFilePath, loaded_data) ||
            !CanLoadModeLevel(loaded_data)) {
          std::cout << "\nОШибка: неверный файл загрузки\n";
          std::cout << "Нажмите любую клавишу для продолжения...";
          input_.GetRawKey();
        } else {
          RunLoadedGame(loaded_data);
        }
        break;
      }
      case '5': {
      use_file_visual_ = !use_file_visual_;
      break;
    }
      default:
        break;
    }
  }
}

void GameMenu::RenderField(const PlayingField& field) const {
  if (use_file_visual_) {
    file_render_.Render(field);
  } else {
    render_.Render(field);
  }
}