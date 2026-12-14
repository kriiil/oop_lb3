#ifndef FIELD_RENDER_H
#define FIELD_RENDER_H

#include <iostream>
#include <string>
#include <vector>

#include "ability.h"
#include "game_cycle.h"
#include "playing_cell.h"
#include "playing_field.h"
#include "robot.h"
#include "status.h"
#include "visual_config.h"

template <bool UseFile = false>
class FieldRender {
  public:
    void Render(const PlayingField& board_game) const;
    void AdditionalInfo(const Robot& plaing_robot,
                        const GameCycle& curr_cycle) const;
    void ClearConsole() const;
    void DrawLevelUpMenu(bool can_learn_new) const;
    void DrawAvailableAbilities(const std::vector<IAbility*>& abilities) const;
    void DrawCurrentAbilities(const Robot& robot) const;
    void DrawStartAbilityMenu() const;
    void DrawAbilityCastSelection(const Robot& robot) const;
    void DrawEndLevel(bool is_player_alive) const;
    void DrawFirst(bool use_file_visual = false) const;

  private:
    VisualConfig visual_{UseFile};

    void DrawCurr() const;
    void DrawFloor(int lenght) const;
    void PrintCell(const VisualConfig::EntityVisual& v) const;
    std::string StringPattern(int curr_value, int max_value,
                            int bar_lenght) const;
};

template <bool UseFile>
void FieldRender<UseFile>::DrawCurr() const {
    std::cout << "|\n";
}

template <bool UseFile>
void FieldRender<UseFile>::DrawFloor(int lenght) const {
    for (int x = 0; x < lenght; x++) {
        std::cout << "+---";
    }
    std::cout << "+\n";
}

template <bool UseFile>
void FieldRender<UseFile>::PrintCell(const VisualConfig::EntityVisual& v) const {
    const std::string reset = v.color.empty() ? "" : "\033[0m";
    std::cout << "|";
    if (v.symbol.size() == 1) {
        std::cout << " " << v.color << v.symbol << reset << " ";
    }else if (v.symbol.size() == 2) {
        std::cout << " " << v.color << v.symbol << reset;
    }else {
        std::cout << v.color << v.symbol.substr(0, 3) << reset;
    }
}

template <bool UseFile>
void FieldRender<UseFile>::Render(const PlayingField& board_game) const {
    int mode = board_game.GetRenderMode();
    std::cout << "\n[Изменения отображения(нажмите 'M')]: ";
    switch (mode)
    {
    case 0:
        std::cout << "Normal\n";
        break;
    case 1:
        std::cout << "\033[1;31mHighlight Enemies\033[0m\n";
        break;
    case 2:
        std::cout << "\033[1;33mHighlight Obstacles\033[0m\n";
        break;
    case 3:
        std::cout << "\033[1;36mHighlight Status Cells\033[0m\n";
        break;
    default:
        break;
    }

    int lenght = board_game.GetLenght();
    int height = board_game.GetHeight();
    for (int y = 0; y < height; y++) {
    DrawFloor(lenght);
    for (int x = 0; x < lenght; x++) {
        const PlayingCell& cell = board_game.GetCell(x, y);
        const Robot* robot_on_cell = cell.GetRobotOnCell();

        if (!cell.GetExplored() && !cell.GetVisible()) {
            PrintCell(visual_.GetVisual("FOG", mode));
        }else if (cell.GetFactoryPart() > 0) {
            std::string key = "FACTORY_" + std::to_string(cell.GetFactoryPart());
            PrintCell(visual_.GetVisual(key, mode));
        }else if (!cell.IsGoodForStep()) {
            PrintCell(visual_.GetVisual("WALL", mode));
        }else if (robot_on_cell != nullptr && robot_on_cell->GetPlayer() &&
                    !robot_on_cell->GetAI()) {
            PrintCell(visual_.GetVisual("PLAYER", mode));
        }else if (robot_on_cell != nullptr && robot_on_cell->GetPlayer() &&
                    robot_on_cell->GetAI() && cell.GetVisible()) {
            PrintCell(visual_.GetVisual("FRIEND", mode));
        }else if (robot_on_cell != nullptr && !robot_on_cell->GetPlayer() &&
                    cell.GetVisible()) {
            PrintCell(visual_.GetVisual("ENEMY", mode));
        }else if (cell.HasStatuses()) {
            PrintCell(visual_.GetVisual("STATUS", mode));
        }else {
            PrintCell(visual_.GetVisual("EMPTY", mode));
        }
    }
    DrawCurr();
    }
    DrawFloor(lenght);
}

template <bool UseFile>
std::string FieldRender<UseFile>::StringPattern(int curr_value, int max_value,
                                    int bar_lenght) const {
    int lenght = (curr_value*bar_lenght)/ max_value;
    return "[" + std::string(lenght, '#') + std::string(bar_lenght - lenght, '.') + "] ";
}

template <bool UseFile>
void FieldRender<UseFile>::DrawLevelUpMenu(bool can_learn_new) const {
    std::cout << "\n=========================================\n";
    std::cout << "         ПОВЫШЕНИЕ РАНГА РОБОТА!         \n";
    std::cout << "=========================================\n";
    if (can_learn_new) {
        std::cout << "1. Изучить новую способность\n";
        std::cout << "2. Улучшить имеющуюся способность\n";
        std::cout << "Ваш выбор:";
    }else {
        std::cout << "Все способности уже получены!\n";
        std::cout << "Доступно только улучшение.\n";
        std::cout << "Нажмите любую клавишу для продолжения...";
    }
}

template <bool UseFile>
void FieldRender<UseFile>::DrawAvailableAbilities(const std::vector<IAbility*>& abilities) const {
    std::cout << "\nДоступные для изучения способности:\n";
    for (size_t i = 0; i < abilities.size(); ++i) {
        std::cout << i + 1 << ". " << abilities[i]->GetName() << "\n";
    }
    std::cout << "Выберите номер способности: ";
}

template <bool UseFile>
void FieldRender<UseFile>::DrawCurrentAbilities(const Robot& robot) const {
    std::cout << "\nВыберите способность для улучшения:\n";
    for (size_t i = 0; i < robot.GetAbilitiesCount(); ++i) {
        const IAbility* ability = robot.GetAbility(i);
        if (ability != nullptr) {
            std::cout << (i + 1) << ". " << ability->GetName() << "\n";
        }
    }
    std::cout << "Выберите номер: ";
}

template <bool UseFile>
void FieldRender<UseFile>::AdditionalInfo(const Robot& plaing_robot,
                                          const GameCycle& curr_cycle) const {
    int healh = plaing_robot.GetHealth();
    int max_health = plaing_robot.GetMaxHealth();
    int energy = plaing_robot.GetEnergy();
    int max_energy = plaing_robot.GetMaxEnergy();
    int rank = plaing_robot.GetRank();
    int exp = plaing_robot.GetExperience();
    int next_exp = plaing_robot.GetQuantityForNextRank();

    std::cout << "+======================= PLAYER STATUS =======================+\n";
    std::cout << "   Rank:   " << rank << "\n";
    std::cout << "   EXP:    " << StringPattern(exp, next_exp, 10) << exp << '/'
            << next_exp << '\n';
    std::cout << "   Health: " << StringPattern(healh, max_health, 10) << healh
            << '/' << max_health << '\n';
    std::cout << "   Energy: " << StringPattern(energy, max_energy, 10) << energy
            << '/' << max_energy << '\n';
    std::cout << "   Moves: " << plaing_robot.GetSpeed() << '/'
            << plaing_robot.GetMaxSpeed() << '\n';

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
                << " [Cost: " << cost << " EN]\n";
        }
    }else {
        std::cout << "   Ability: Нет активных способностей\n";
    }

    std::cout << "+======================= ENEMIES STATUS =======================+\n";
    std::cout << "Living enemies: " << curr_cycle.NumberOfLiveEnemies() << "/"
            << curr_cycle.GetSizeEnemy() << "\n";
    for (int i = 0; i < curr_cycle.GetSizeEnemy(); i++) {
        Robot& enemy = curr_cycle.GetEnemy(i);
        std::cout << "* enemy " << i + 1 << ": " << enemy.GetHealth() << '/'
                    << enemy.GetMaxHealth() << " HP\n";
    }
    std::cout << "+======================= FRIENDS STATUS =======================+\n";
    for (int i = 0; i < curr_cycle.GetSizeFriends(); i++) {
        Robot& friend_robot = curr_cycle.GetFriend(i);
        std::cout << "* friend " << i + 1 << ": " << friend_robot.GetHealth() << '/'
                    << friend_robot.GetMaxHealth() << " HP\n";
    }
    std::cout << "+============================================================+";
}

template <bool UseFile>
void FieldRender<UseFile>::DrawStartAbilityMenu() const {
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

template <bool UseFile>
void FieldRender<UseFile>::DrawAbilityCastSelection(const Robot& robot) const {
    std::cout << "\nКакую способность применить?\n";
    for (size_t i = 0; i < robot.GetAbilitiesCount(); ++i) {
        const IAbility* ability = robot.GetAbility(i);
        if (ability != nullptr) {
            std::cout << i + 1 << ". " << ability->GetName() << " ["
                    << ability->GetEnergyApply() << " EN]\n";
        }
    }
    std::cout << "Нажмите номер способности: ";
}

template <bool UseFile>
void FieldRender<UseFile>::ClearConsole() const {
    std::cout << "\033[2J\033[H" << std::flush;
}

template <bool UseFile>
void FieldRender<UseFile>::DrawEndLevel(bool is_player_alive) const {
    if (is_player_alive) {
        std::cout << "\n\n\nВы выиграли! все враги повержены\n\n";
    }else {
        std::cout << "\n\n\nВы проиграли. Враги оказались сильнее\n\n";
    }
}

template <bool UseFile>
void FieldRender<UseFile>::DrawFirst(bool use_file_visual ) const {
    std::cout << "=========================================\n";
    std::cout << "               ГЛАВНОЕ МЕНЮ              \n";
    std::cout << "=========================================\n";
    std::cout << "1. Бесконечный режим\n";
    std::cout << "2. Случайные уровни\n";
    std::cout << "3. Уровни из файла\n";
    std::cout << "4. Загрузить сохраненную игру\n";
    std::cout << "5. Визуализация: "
        << (use_file_visual ? "Из файла (visual_config.txt)": "Стандартная")<< "\n";
    std::cout << "0. Выход\n";
    std::cout << "-----------------------------------------\n";
    std::cout << "Выберите режим: ";
}

#endif