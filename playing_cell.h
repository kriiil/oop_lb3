#ifndef PLAYING_CELL_H
#define PLAYING_CELL_H

#include "robot.h"

class PlayingCell{
    public:
      PlayingCell(bool good_for_step, bool is_free_cell,
                  int cell_cost);
      ~PlayingCell();
      void SetFree(bool is_free_cell);
      void ChageRobot(Robot* new_robot);
      void ChangeExplored();
      void ChangeVisible(bool is_visible);
      void ChangeFactoryPart(int num_part);

      void AddStatus(IStatus* status);
      bool HasStatuses() const;
      void ApplyAndRemoveStatus(Robot& robot);
      void ClearStatuses();
      

      bool IsFree() const;
      bool IsGoodForStep() const;
      Robot* GetRobotOnCell() const;
      int GetCellCost() const;
      bool GetExplored() const;
      bool GetVisible() const;
      int GetFactoryPart() const;
      const std::vector<IStatus*>& GetStatuses() const;

    private:
      int factory_part_ = -1;
      bool good_for_step_ = true;
      bool is_free_cell_ = true;
      Robot* occupant_ = nullptr;
      int cell_cost_ = 1; 
      bool is_explored_ = false; 
      bool is_visible_ = false; 

      std::vector<IStatus*> cell_statuses_;

      void SetGoodForStep(bool is_good);
      friend class PlayingField;
};

#endif