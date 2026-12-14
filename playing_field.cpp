#include <vector>
#include <stdexcept>
#include "playing_field.h"


PlayingField::PlayingField(int length, int height){
    CheckNormalValue(length, kMinLength, kMaxLength);
    num_cell_length_ = length;

    CheckNormalValue(height, kMinHeight, kMaxHeight);
    num_cell_height_ = height;

    board_game_ = std::vector<std::vector<PlayingCell>>(num_cell_height_,
        std::vector<PlayingCell>(num_cell_length_,PlayingCell(true,true,1)));
}

void PlayingField::KillRobot(PlayingCell& cell){
    cell.SetFree(true); 
    cell.ChageRobot(nullptr);
}

void PlayingField::KillRobotCoord(int x, int y){
    if (!CheckValidCoord(x,y)) return;
    ChangeCellFree(x,y,true);
    ChangeCellRobot(x,y,nullptr);
}

bool PlayingField::MoveRobot(Robot& robot, int curr_x, int curr_y){
    if (curr_x < 0 || curr_x >= num_cell_length_ || 
        curr_y < 0 || curr_y >= num_cell_height_) {
            return false; 
        }
    PlayingCell& new_cell = board_game_[curr_y][curr_x];
    PlayingCell& prev_cell = board_game_[robot.GetY()][robot.GetX()];


    if (!new_cell.IsGoodForStep() || new_cell.GetCellCost() > robot.GetSpeed()){
        return false;
    }else if (!new_cell.IsFree() && new_cell.IsGoodForStep()) {
        Robot* robot_on_new_cell = new_cell.GetRobotOnCell();
        if (robot_on_new_cell == nullptr) return false;

        if (robot_on_new_cell->GetPlayer() == robot.GetPlayer() && 
           ( robot_on_new_cell->GetHealth() == robot_on_new_cell->GetMaxHealth() || 
            !robot.GetPlayer())) {
            return false;
        }

        robot.InterplayWithOtherRobot(robot.GetAttack(), robot_on_new_cell);
        if (robot_on_new_cell->GetHealth() == 0){
                KillRobot(new_cell);
        }
        robot.ChangeSpeed(robot.GetSpeed() - new_cell.GetCellCost());
    } else if (new_cell.IsGoodForStep()){
        prev_cell.SetFree(true);
        new_cell.SetFree(false); 
        robot.ChangePosition(curr_x, curr_y);
        prev_cell.ChageRobot(nullptr);
        new_cell.ChageRobot(&robot);
        robot.ChangeSpeed(robot.GetSpeed() - new_cell.GetCellCost());
        if (new_cell.HasStatuses()) {
            new_cell.ApplyAndRemoveStatus(robot);
        }
    }
    return true;
}

void PlayingField::ChangeCellGoodForStep(int x, int y, bool is_good){
        if (x >=  0 && x < num_cell_length_ && y >= 0 && y < num_cell_height_){
          board_game_[y][x].SetGoodForStep(is_good);
        }
}

void PlayingField::ChangeCellVision(int x_curr, int y_curr, int distance_vision){ 
    for (int y = 0; y < num_cell_height_; y++){
        for (int x = 0; x < num_cell_length_; x++){
            int distance = abs(x_curr - x) + abs(y_curr - y);
            if (distance <= distance_vision){
                board_game_[y][x].ChangeVisible(true);
                if (!board_game_[y][x].IsGoodForStep()){
                    board_game_[y][x].ChangeExplored();
                }
            } else{
                board_game_[y][x].ChangeVisible(false);
            }
        }
    }
}

void PlayingField::ChangeCellExplored(int x_curr, int y_curr){
    if (CheckValidCoord(x_curr, y_curr)) {
        board_game_[y_curr][x_curr].ChangeExplored();
    }
}

void PlayingField::ChangeCellFree(int x_curr, int y_curr, bool is_free){
    if (CheckValidCoord(x_curr, y_curr)){
            board_game_[y_curr][x_curr].SetFree(is_free);
        }
}

void PlayingField::ChangeCellRobot(int x_curr, int y_curr, Robot* new_robot){
    if (CheckValidCoord(x_curr, y_curr)){
        board_game_[y_curr][x_curr].ChageRobot(new_robot);
    }
}

void PlayingField::ChangeCellFactory(int curr_x, int curr_y,int num_factory){
    if (num_factory > 0 && num_factory <= 4){
        board_game_[curr_y][curr_x].ChangeFactoryPart(num_factory);
    }
}

void PlayingField::CheckNormalValue(int value, int min_parameter,
int max_parameter) const{
if (value > max_parameter || value < min_parameter) 
    throw std::invalid_argument("PlayingField: Impossible value.");
}


bool PlayingField::CheckValidCoord (int x, int y) const{
    return x >= 0 && x < num_cell_length_ 
        && y >= 0 && y < num_cell_height_;
}

int PlayingField::GetLenght() const { return num_cell_length_; }     
int PlayingField::GetHeight() const { return num_cell_height_; }
const PlayingCell& PlayingField::GetCell(int x,int y) const{
   if  (x < 0 || x >= num_cell_length_ || 
        y < 0 || y >= num_cell_height_){
    return empty_cell_; 
   }
    return board_game_[y][x];
}
bool PlayingField::CheckValidCell(int x, int y) const{ 
    if (GetCell(x,y).IsFree() && GetCell(x,y).IsGoodForStep()){
        return true;
    } return false;
}

void PlayingField::ToggleRenderMode() { 
    render_mode_ = (render_mode_ + 1) % 4; }
    
int PlayingField::GetRenderMode() const { return render_mode_; }

void PlayingField::Reset(int lenght, int height){
    CheckNormalValue(lenght, kMinLength, kMaxLength);
    num_cell_length_ = lenght;

    CheckNormalValue(height, kMinHeight, kMaxHeight);
    num_cell_height_ = height;

    board_game_ = std::vector<std::vector<PlayingCell>>(num_cell_height_,
        std::vector<PlayingCell>(num_cell_length_,PlayingCell(true,true,1)));
}

void PlayingField::AddCellStatus(int x, int y, IStatus* status){
    if (CheckValidCoord(x,y)){
        board_game_[y][x].AddStatus(status); 
    }
}

void PlayingField::SetRenderMode(int mode){
    if (mode >= 0 && mode <= 3){
        render_mode_ = mode; 
    }
}