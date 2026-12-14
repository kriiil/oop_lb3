#ifndef SAVE_SYSTEM_H
#define SAVE_SYSTEM_H

#include <istream>
#include <ostream>
#include <string>
#include <vector>

#include "save_data.h"

class SaveSystem {
 public:
  bool SaveToFile(const std::string& file_path,
                  const GameSaveData& data) const;
  bool LoadFromFile(const std::string& file_path,
                    GameSaveData& out_data) const;

 private:
  const int kMinFieldSize = 4;
  const int kMaxFieldSize = 256;
  const int kMaxRenderMode = 3;
  const size_t kPlayerAbilitiesCount = 4;
  const size_t kMaxCellStatuses = 2;
  const size_t kMaxRobotStatuses = 4;
  const int kMaxUpgradeCount = 1000;

  bool IsValidMode(const std::string& mode) const;
  bool IsValidStatus(const StatusData& status) const;
  bool IsValidAiAbility(const std::string& ability) const;

  void WriteStatus(std::ostream& out, const StatusData& status) const;
  void WriteAiRobots(std::ostream& out, const std::string& tag,
                     const std::vector<AiRobotData>& robots) const;

  bool ReadStatus(std::istream& in, StatusData& status) const;
  bool ReadCells(std::istream& in, GameSaveData& data,
                 std::vector<std::vector<bool>>& passable,
                 std::vector<std::vector<int>>& factory_parts) const;
  bool ReadPlayer(std::istream& in, GameSaveData& data,
                  const std::vector<std::vector<bool>>& passable,
                  std::vector<std::vector<bool>>& occupied) const;
  bool ReadAiRobots(std::istream& in, const std::string& expected_tag,
                    int length, int height,
                    const std::vector<std::vector<bool>>& passable,
                    std::vector<std::vector<bool>>& occupied,
                    std::vector<AiRobotData>& out_robots) const;
  bool ReadFactories(std::istream& in, int length, int height,
                     const std::vector<std::vector<bool>>& passable,
                     const std::vector<std::vector<int>>& factory_parts,
                     const std::vector<std::vector<bool>>& occupied,
                     std::vector<FactoryData>& out_factories) const;
};

#endif  