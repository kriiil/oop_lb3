#include "playing_cell.h"
#include <random>
#include "status.h"
#include "shield_status.h"
#include "burn_status.h"
#include "slowdown_status.h"
#include "overload_status.h"

PlayingCell::PlayingCell(bool good_for_step, bool is_free_cell,
                        int cell_cost)
: good_for_step_(good_for_step), is_free_cell_(is_free_cell),
cell_cost_(cell_cost){}

PlayingCell::~PlayingCell() {
  ClearStatuses();
}

void PlayingCell::ClearStatuses() {
  for (IStatus* status : cell_statuses_) {
    delete status;
  }
  cell_statuses_.clear();
}

void PlayingCell::SetFree(bool is_free_cell){
    is_free_cell_ = is_free_cell; 
}

void PlayingCell::ChageRobot(Robot* new_robot){
    occupant_ = new_robot; 
}

void PlayingCell::SetGoodForStep(bool is_good){
    good_for_step_ = is_good;
}

void PlayingCell::ChangeExplored(){
    if (is_explored_) return; 
    else is_explored_ = true;
}

void PlayingCell::ChangeVisible(bool is_visible){
    is_visible_ = is_visible;
}

void PlayingCell::ChangeFactoryPart(int num_part){
    factory_part_ = num_part;
}

void PlayingCell::AddStatus(IStatus* status) {
  if (status == nullptr) return;
  if (cell_statuses_.size() < 2) {
    cell_statuses_.push_back(status);
  } else {
    delete status;
  }
}

void PlayingCell::ApplyAndRemoveStatus(Robot& robot) {
    if (cell_statuses_.empty()) return;
    int index = 0;
    if (cell_statuses_.size() > 1) {
        std::random_device rd;
        std::mt19937 gen(rd());
        int max_idx = cell_statuses_.size() - 1;
        std::uniform_int_distribution<int> dist(0, max_idx);
        index = dist(gen);
    }
    IStatus* cell_st = cell_statuses_[index];
    if (cell_st == nullptr) return;

    std::string name = cell_st->GetName();
    if (name == "Shield") {
        robot.ApplyStatus(new Shield(cell_st->GetValue()));
    } else if (name == "Burn") {
        robot.ApplyStatus(new Burn(cell_st->GetDamage(), cell_st->GetValue()));
    } else if (name == "Slowdown") {
        robot.ApplyStatus(new SlownDown(cell_st->GetValue()));
    } else if (name == "Overload") {
        robot.ApplyStatus(new Overload());
    }

    delete cell_st;
    cell_statuses_.erase(cell_statuses_.begin() + index);
}

bool PlayingCell::IsFree() const { return is_free_cell_; }
bool PlayingCell::IsGoodForStep() const { return good_for_step_; }
Robot* PlayingCell::GetRobotOnCell() const {return occupant_;}
int PlayingCell::GetCellCost() const { return cell_cost_; }
bool PlayingCell::GetExplored() const{ return is_explored_; }
bool PlayingCell::GetVisible() const{return is_visible_;}
int PlayingCell::GetFactoryPart() const {return factory_part_;}
bool PlayingCell::HasStatuses() const { return !cell_statuses_.empty(); }
const std::vector<IStatus*>& PlayingCell::GetStatuses() const {return cell_statuses_; }
