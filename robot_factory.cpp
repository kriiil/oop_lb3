
#include <iostream>
#include "robot_factory.h"

RobotFactory::RobotFactory(int x, int y, int interval_spawn, const Robot& enemy_template): 
x_(x), y_(y), interval_spawn_(interval_spawn), turns_until_spawn_(interval_spawn_),
enemy_template_(enemy_template){}


void RobotFactory::OnTurn(PlayingField& board_game, std::vector<Robot*> &enemies,
            std::vector<Robot> &enemies_storage){
        turns_until_spawn_--;

        if (turns_until_spawn_ <= 0){
            SpawnEnemy(board_game, enemies, enemies_storage);
            turns_until_spawn_ = interval_spawn_;
        }
}

void RobotFactory::MakeFactory(PlayingField& board_game ){
    bool all_free = board_game.GetCell(x_, y_).IsFree() &&
                    board_game.GetCell(x_ + 1, y_).IsFree() &&
                    board_game.GetCell(x_, y_ + 1).IsFree() &&
                    board_game.GetCell(x_ + 1, y_ + 1).IsFree();


    if (all_free) {
        board_game.ChangeCellFree(x_, y_, false);
        board_game.ChangeCellFree(x_ + 1, y_, false);
        board_game.ChangeCellFree(x_, y_ + 1, false);
        board_game.ChangeCellFree(x_ + 1, y_ + 1, false);

        board_game.ChangeCellGoodForStep(x_, y_, false);
        board_game.ChangeCellGoodForStep(x_ + 1, y_, false);
        board_game.ChangeCellGoodForStep(x_, y_ + 1, false);
        board_game.ChangeCellGoodForStep(x_ + 1, y_ + 1, false);

        board_game.ChangeCellFactory(x_, y_, 1);
        board_game.ChangeCellFactory(x_ + 1, y_, 2);
        board_game.ChangeCellFactory(x_, y_ + 1, 3);
        board_game.ChangeCellFactory(x_ + 1, y_ + 1, 4);
    }
}

void RobotFactory::SpawnEnemy(PlayingField& board_game, 
    std::vector<Robot*>& enemies, std::vector<Robot>& enemies_storage){
        std::random_device rd; 
        std::mt19937 gen(rd());
        std::uniform_int_distribution<int> dist(0,7);

        bool result = false; 
        int attemps = 0;
        while (!result && attemps < 8){
            int rand_cell = dist(gen);
            int curr_x = x_; 
            int curr_y = y_; 
            switch (rand_cell) {
            case 0: 
                curr_y -= 1;    
                break;
            case 1: 
                curr_x += 1; 
                curr_y -= 1;
                 break;
            case 2: 
                curr_x += 2; 
                break;
            case 3: 
                curr_y += 2; 
                break;
            case 4: 
                curr_x += 1; 
                curr_y += 2;    
                break;
            case 5: 
                curr_x += 2; 
                curr_y += 1; 
                break;
            case 6: 
                curr_x -= 1; 
                curr_y += 1; 
                break;
            case 7: 
                curr_x -= 1; 
                break;
        }

        if (CheckNormalCell(board_game, curr_x, curr_y)) {
            RecordingNewEnemy(board_game, enemies, enemies_storage, curr_x, curr_y);
            result = true; 
        }
        attemps++;
        }
}  

void RobotFactory::RecordingNewEnemy(PlayingField& board_game,
    std::vector<Robot*>& enemies, std::vector<Robot>& enemies_storage,
    int curr_x, int curr_y){

    enemies_storage.push_back(enemy_template_);

    enemies.clear();

    for (size_t i = 0; i < enemies_storage.size(); ++i) {
        enemies.push_back(&enemies_storage[i]);
    }

    Robot& new_enemy = enemies_storage.back();

    new_enemy.ChangePosition(curr_x, curr_y);

    board_game.ChangeCellFree(curr_x, curr_y, false);
    board_game.ChangeCellRobot(curr_x, curr_y, &new_enemy);
}

bool RobotFactory::CheckNormalCell(PlayingField& board_game,
    int x_curr, int y_curr){
    if (x_curr < 0 || x_curr >= board_game.GetLenght() || 
        y_curr < 0 || y_curr >= board_game.GetHeight()) {
        return false;
    }
    const PlayingCell& cell = board_game.GetCell(x_curr, y_curr);
    return cell.IsFree() && cell.IsGoodForStep(); 
}



int RobotFactory::GetX() const {return x_;}
int RobotFactory::GetY() const {return y_; }
int RobotFactory::GetIntervalSpawn() const {return interval_spawn_; }
int RobotFactory::GetTurnsUntilSpawn() const {return turns_until_spawn_; }
const Robot& RobotFactory::GetEnemyTemplate() const {return enemy_template_; }
void RobotFactory::SetTurnsUntilSpawn(int turns) {
    if (turns >= 0) turns_until_spawn_ = turns; 
}