#ifndef ROBOT_FACTORY_H
#define ROBOT_FACTORY_H

#include <stdexcept>
#include <random>
#include "robot.h"
#include "game_cycle.h"

class RobotFactory{
    public: 
        RobotFactory(int x, int y, int interval_spawn, const Robot& enemy_template);
        void MakeFactory(PlayingField& board_game);
        void SpawnEnemy(PlayingField& board_game, std::vector<Robot*> &enemies,
            std::vector<Robot> &enemies_storage);
        void OnTurn(PlayingField& board_game, std::vector<Robot*> &enemies,
            std::vector<Robot> &enemies_storage);

        int GetX() const;
        int GetY() const;
        int GetIntervalSpawn() const;
        int GetTurnsUntilSpawn() const;
        const Robot& GetEnemyTemplate() const;
        void SetTurnsUntilSpawn(int turns);
    private: 
        int x_ = 0;
        int y_ = 0;
        int interval_spawn_ ;
        int turns_until_spawn_;
        Robot enemy_template_; 
        bool CheckNormalCell(PlayingField& board_game, 
            int x_plus, int y_plus);
        void RecordingNewEnemy(PlayingField& board_game, std::vector<Robot*> &enemies,
            std::vector<Robot> &enemies_storage,  int curr_x, int curr_y);
};

#endif