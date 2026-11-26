#include <iostream>
#include <string>
#include "field_render.h"
#include "game_cycle.h"
#include "ability.h"
#include "status.h"
#include "playing_cell.h"

void FieldRender::DrawCurr() const{
    std::cout<<"|";
    std::cout<<"\n";
}


void FieldRender::DrawFloor(int lenght) const{
    for (int x = 0; x < lenght; x++){
            std::cout<<"+---";}
        std::cout<<"+\n";
}

void FieldRender::Render(const PlayingField& board_game) const{
    int mode = board_game.GetRenderMode();
    std::cout << "\n[Display Mode (Press 'M' to switch)]: ";
    if (mode == 0) {
        std::cout << "Normal\n";
    } else if (mode == 1) {
        std::cout << "\033[1;31mHighlight Enemies\033[0m\n";
    } else if (mode == 2) {
        std::cout << "\033[1;33mHighlight Obstacles\033[0m\n";
    } else if (mode == 3) {
        std::cout << "\033[1;36mHighlight Status Cells\033[0m\n";
    }

    int lenght = board_game.GetLenght();
    int height = board_game.GetHeight();
    for (int y = 0; y < height; y++){
        DrawFloor(lenght);
        for (int x = 0; x < lenght; x++){
            const PlayingCell& cell = board_game.GetCell(x, y);
            const Robot* robot_on_cell = cell.GetRobotOnCell();
            if (!cell.GetExplored() && !cell.GetVisible()) {
                std::cout << "|???";
                continue;
            }
            if (cell.GetFactoryPart() > 0) {  
                DrawFactory(cell.GetFactoryPart());
                continue;
            }
            if (!cell.IsGoodForStep()) {
                if (mode == 2) {
                    std::cout << "| \033[1;33m#\033[0m ";
                } else {
                    std::cout << "| # ";
                }
            }else if (robot_on_cell != nullptr && robot_on_cell->GetPlayer() && !robot_on_cell->GetAI()) {
                std::cout << "| P ";
            }else if (robot_on_cell != nullptr && robot_on_cell->GetPlayer() && robot_on_cell->GetAI() && cell.GetVisible()) {
                std::cout << "| F ";
            }else if (robot_on_cell != nullptr && !robot_on_cell->GetPlayer() && cell.GetVisible()) {
                if (mode == 1) {
                    std::cout << "| \033[1;31mE\033[0m ";
                } else {
                    std::cout << "| E ";
                }
            } 
            else {
                if (cell.HasStatuses() && mode == 3) {
                    std::cout << "| \033[1;36mS\033[0m ";
                } else {
                    std::cout << "|   ";
                }
            }
        }
        DrawCurr();
    }
    DrawFloor(lenght);
}

std::string FieldRender::StringPattern(int curr_value, int max_value, int bar_lenght) const{
    int lenght = (curr_value*bar_lenght) / max_value;
    return "[" + std::string(lenght, '#') + std::string(bar_lenght - lenght, '.') + "] ";
}

void FieldRender::DrawFactory(int factory_part) const{
    switch (factory_part)
    {
    case 1:
        std::cout<<"|/--";
        break;
    case 2:
        std::cout<<"|--\\";
        break;
    case 3:
        std::cout<<"||R|";
        break;
    case 4:
        std::cout<<"||F|";
        break;
    }
}

void FieldRender::DrawLevelUpMenu(bool can_learn_new) const {
    std::cout << "\n=========================================\n";
    std::cout << "         ПОВЫШЕНИЕ РАНГА РОБОТА!         \n";
    std::cout << "=========================================\n";
    if (can_learn_new) {
        std::cout << "1. Изучить новую способность\n";
        std::cout << "2. Улучшить имеющуюся способность\n";
        std::cout << "Ваш выбор: ";
    } else {
        std::cout << "Все способности уже получены!\n";
        std::cout << "Доступно только улучшение.\n";
        std::cout << "Нажмите любую клавишу для продолжения...";
    }
}

void FieldRender::DrawAvailableAbilities(const std::vector<IAbility*>& abilities) const {
    std::cout << "\nДоступные для изучения способности:\n";
    for (size_t i = 0; i < abilities.size(); ++i) {
        std::cout << i + 1 << ". " << abilities[i]->GetName() << "\n";
    }
    std::cout << "Выберите номер способности: ";
}

void FieldRender::DrawCurrentAbilities(const Robot& robot) const {
  std::cout << "\nВыберите способность для улучшения:\n";
  for (size_t i = 0; i < robot.GetAbilitiesCount(); ++i) {
    const IAbility* ability = robot.GetAbility(i);
    if (ability != nullptr) {
      std::cout << (i + 1) << ". " << ability->GetName() << "\n";
    }
  }
  std::cout << "Выберите номер: ";
}

void FieldRender::AdditionalInfo(const Robot& plaing_robot, const GameCycle& curr_cycle) const {
    int healh = plaing_robot.GetHealth(); 
    int max_health = plaing_robot.GetMaxHealth();
    int energy = plaing_robot.GetEnergy();
    int max_energy = plaing_robot.GetMaxEnergy();
    int rank = plaing_robot.GetRank();
    int exp = plaing_robot.GetExperience();
    int next_exp = plaing_robot.GetQuantityForNextRank();

    std::cout << "+======================= PLAYER STATUS =======================+\n";
    std::cout << "   Rank:   " << rank << "\n";
    std::cout << "   EXP:    " << StringPattern(exp, next_exp, 10) << exp << '/' << next_exp << '\n';
    std::cout << "   Health: " << StringPattern(healh, max_health, 10)<< healh <<'/'<<max_health<<'\n';
    std::cout << "   Energy: " <<StringPattern(energy, max_energy, 10)<< energy <<'/'<<max_energy<<'\n';
    std::cout << "   Moves: " << plaing_robot.GetSpeed() <<'/' << plaing_robot.GetMaxSpeed() << '\n';

    std::cout << "   Statuses: ";
    const std::vector<IStatus*>& statuses = plaing_robot.GetStatuses();
    if (statuses.empty()) {
        std::cout << "None\n";
    } else {
        for (size_t i = 0; i < statuses.size(); ++i) {
            const IStatus* st = statuses[i];
            if (st != nullptr) {
                std::cout << "[" << st->GetName() << ": " << st->GetValue() << "] ";
            }
        }
        std::cout << "\n";
    }

    if (plaing_robot.HasAbility()) {
        std::cout << "   Abilities:\n";
        for (size_t i = 0; i < plaing_robot.GetAbilitiesCount(); ++i) {
            const IAbility* ability = plaing_robot.GetAbility(i);
            if (ability == nullptr) continue;

            int cost = ability->GetEnergyApply();
            std::cout << "     * [" << i + 1 << "] " << ability->GetName() 
                    << " [Cost: " << cost << " EN]";
        }
    } else {
        std::cout << "   Ability: Нет активных способностей\n";
    }

    std::cout << "+======================= ENEMIES STATUS =======================+\n";
    std::cout << "Living enemies: " << curr_cycle.NumberOfLiveEnemies() << "/" << curr_cycle.GetSizeEnemy() << "\n";
    for (int i = 0; i < curr_cycle.GetSizeEnemy(); i++){
        Robot& enemy = curr_cycle.GetEnemy(i);
        std::cout << "* enemy " << i+1 << ": " << enemy.GetHealth() << '/' << enemy.GetMaxHealth() << " HP\n";
    }
    std::cout << "+======================= FRIENDS STATUS =======================+\n";
    for (int i = 0; i < curr_cycle.GetSizeFriends(); i++){
        Robot& friend_robot = curr_cycle.GetFriend(i);
        std::cout << "* friend " << i+1 << ": " << friend_robot.GetHealth() << '/' << friend_robot.GetMaxHealth() << " HP\n";
    }
    std::cout << "+============================================================+";

}

void FieldRender::DrawStartAbilityMenu() const {
  std::cout << "\n=========================================\n";
  std::cout << "            ВЫБОР СПОСОБНОСТИ            \n";
  std::cout << "=========================================\n";
  std::cout << "1. Удар всех роботов вокруг себя с радиусом 1\n";
  std::cout << "2. Дальний удар наносит удар одному противнику \n";
  std::cout << "3. Лечение восстанавливает здоровье           \n";
  std::cout << "4. Телепортация позволяет переместиться на любую клетку\n";
  std::cout << "   в радиусе 5-ти клеток\n";
  std::cout << "-----------------------------------------\n";
  std::cout << "нажмите клавишу от 1 до 4: ";
}

void FieldRender::DrawAbilityCastSelection(const Robot& robot) const {
  std::cout << "\nКакую способность применить?\n";
  for (size_t i = 0; i < robot.GetAbilitiesCount(); ++i) {
    const IAbility* ability = robot.GetAbility(i);
    if (ability != nullptr) {
      std::cout << i + 1 << ". " << ability->GetName() 
                << " [" << ability->GetEnergyApply() << " EN]\n";
    }
  }
  std::cout << "Нажмите номер способности: ";
}

void FieldRender::ClearConsole() const {
    std::cout << "\033[2J\033[H" << std::flush;
}



