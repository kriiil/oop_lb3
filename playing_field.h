#ifndef PLAYING_FIELD_H
#define PLAYING_FIELD_H

#include <vector>
#include <stdexcept>
#include "robot.h"
#include "playing_cell.h"

class PlayingField{
    public:
      PlayingField(int length, int height);

      void KillRobot(PlayingCell& cell);
      bool MoveRobot(Robot& robot, int curr_x, int curr_y);

      int GetLenght() const;
      int GetHeight() const;
      bool CheckValidCell(int x, int y) const;
      const PlayingCell& GetCell(int x,int y) const;
      void ChangeCellGoodForStep(int x, int y, bool is_good);
      void ChangeCellVision(int x_curr, int y_curr, int distance);
      void ChangeCellExplored(int x_curr, int y_curr);
      void ChangeCellFree(int curr_x, int curr_y, bool is_free); 
      void ChangeCellRobot(int curr_x, int curr_y, Robot* new_robot);
      void ChangeCellFactory(int curr_x, int curr_y, int num_factory);
      bool CheckValidCoord (int x, int y) const;
      void KillRobotCoord(int x, int y);
      void ToggleRenderMode();
      int GetRenderMode() const;
      void Reset(int lenght, int height); 
      void AddCellStatus(int x, int y, IStatus* status); 
      void SetRenderMode(int mode);

    private:
      int num_cell_length_ = 0;
      int num_cell_height_ = 0;
      std::vector<std::vector<PlayingCell>> board_game_;
      int const kMinLength = 4;
      int const kMaxLength = 256;
      int const kMinHeight = 4;
      int const kMaxHeight = 256;
      PlayingCell empty_cell_{false, false,0};
     int render_mode_ = 0;

      void CheckNormalValue(int value, int min_parameter,
                            int max_parameter) const;
    
      
};
#endif