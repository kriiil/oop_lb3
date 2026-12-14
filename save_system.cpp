#include "save_system.h"

#include <fstream>
#include <set>

bool SaveSystem::IsValidMode(const std::string& mode) const {
  return mode == "ENDLESS" || mode == "RANDOM" || mode == "FILE";
}

bool SaveSystem::IsValidStatus(const StatusData& status) const {
  if (status.name == "Shield" || status.name == "Slowdown") {
    return status.value > 0 && status.damage == 0;
  }
  if (status.name == "Burn") {
    return status.value > 0 && status.damage > 0;
  }
  if (status.name == "Overload") {
    return status.value >= 0 && status.damage == 0;
  }
  return false;
}

bool SaveSystem::IsValidAiAbility(const std::string& ability) const {
  return ability == "NONE" || ability == "HEAL" || ability == "TELEPORT";
}

void SaveSystem::WriteStatus(std::ostream& out,
              const StatusData& status) const {
  out << status.name << ' ' << status.value << ' ' << status.damage;
}

void SaveSystem::WriteAiRobots(std::ostream& out, const std::string& tag,
                               const std::vector<AiRobotData>& robots) const {
  out << tag << ' ' << robots.size() << '\n';
  for (const AiRobotData& robot : robots) {
    out << robot.health << ' ' << robot.max_health << ' ' << robot.attack << ' '
        << robot.energy << ' ' << robot.max_energy << ' ' << robot.x << ' '
        << robot.y << ' ' << robot.speed << ' ' << robot.max_speed << ' '
        << robot.vision_distance << ' ' << robot.ability << ' '
        << robot.statuses.size();
    for (const StatusData& status : robot.statuses) {
      out << ' ';
      WriteStatus(out, status);
    }
    out << '\n';
  }
}

bool SaveSystem::SaveToFile(const std::string& file_path,
                            const GameSaveData& data) const {
  std::ofstream file(file_path);
  if (!file.is_open()) return false;

  file << "MODE " << data.mode << '\n';
  file << "LEVEL " << data.level << '\n';
  file << "FIELD " << data.field_length << ' ' << data.field_height << ' '
       << data.render_mode << '\n';

  file << "CELLS " << data.cells.size() << '\n';
  for (const CellData& cell : data.cells) {
    file << cell.x << ' ' << cell.y << ' ' << (cell.good_for_step ? 1 : 0)
         << ' ' << (cell.explored ? 1 : 0) << ' ' << cell.factory_part << ' '
         << cell.statuses.size();
    for (const StatusData& status : cell.statuses) {
      file << ' ';
      WriteStatus(file, status);
    }
    file << '\n';
  }

  file << "ABILITIES_UPGRADES";
  for (int count : data.ability_upgrades) {
    file << ' ' << count;
  }
  file << '\n';

  const PlayerData& p = data.player;
  file << "PLAYER " << p.health << ' ' << p.max_health << ' ' << p.attack << ' '
       << p.energy << ' ' << p.max_energy << ' ' << p.quantity_for_next_rank
       << ' ' << p.rank << ' ' << p.experience << ' ' << p.x << ' ' << p.y
       << ' ' << p.speed << ' ' << p.max_speed << ' ' << p.vision_distance
       << '\n';

  file << "PLAYER_ABILITIES " << p.ability_indices.size();
  for (size_t idx : p.ability_indices) {
    file << ' ' << idx;
  }
  file << '\n';

  file << "PLAYER_STATUSES " << p.statuses.size() << '\n';
  for (const StatusData& status : p.statuses) {
    WriteStatus(file, status);
    file << '\n';
  }

  WriteAiRobots(file, "ENEMIES", data.enemies);
  WriteAiRobots(file, "FRIENDS", data.friends);

  file << "FACTORIES " << data.factories.size() << '\n';
  for (const FactoryData& f : data.factories) {
    file << f.x << ' ' << f.y << ' ' << f.interval_spawn << ' '
         << f.turns_until_spawn << ' ' << f.template_health << ' '
         << f.template_max_health << ' ' << f.template_attack << ' '
         << f.template_energy << ' ' << f.template_max_energy << ' '
         << f.template_exp_next << ' ' << f.template_speed << ' '
         << f.template_max_speed << ' ' << f.template_vision << '\n';
  }

  file << "END_SAVE\n";
  return file.good();
}

bool SaveSystem::ReadStatus(std::istream& in, StatusData& status) const {
  if (!(in >> status.name >> status.value >> status.damage)) return false;
  return IsValidStatus(status);
}

bool SaveSystem::ReadCells(std::istream& in, GameSaveData& data,
                           std::vector<std::vector<bool>>& passable,
                           std::vector<std::vector<int>>& factory_parts) const {
  std::string tag;
  size_t count = 0;
  if (!(in >> tag >> count) || tag != "CELLS") return false;

  size_t expected = static_cast<size_t>(data.field_length)*data.field_height;
  if (count != expected) return false;

  std::vector<std::vector<bool>> seen(data.field_height, std::vector<bool>(data.field_length, false));
  data.cells.reserve(count);

  for (size_t i = 0; i < count; ++i) {
    CellData cell;
    int good_flag = 0;
    int explored_flag = 0;
    size_t statuses_count = 0;

    if (!(in >> cell.x >> cell.y >> good_flag >>explored_flag >>
          cell.factory_part >> statuses_count)) {
      return false;
    }
    if (cell.x < 0 || cell.x>= data.field_length || cell.y < 0||
        cell.y >= data.field_height) {
      return false;
    }
    if (seen[cell.y][cell.x]) return false;
    if ((good_flag != 0 && good_flag != 1) ||
        (explored_flag != 0 && explored_flag != 1)) {
      return false;
    }
    if (cell.factory_part != -1 &&
        (cell.factory_part < 1 || cell.factory_part > 4)) {
      return false;
    }
    if (cell.factory_part != -1 && good_flag != 0) return false;
    if (statuses_count > kMaxCellStatuses) return false;

    cell.good_for_step = (good_flag == 1);
    cell.explored = (explored_flag == 1);

    for (size_t s = 0; s <statuses_count; ++s) {
      StatusData status;
      if (!ReadStatus(in, status)) return false;
      cell.statuses.push_back(status);
    }

    seen[cell.y][cell.x] = true;
    passable[cell.y][cell.x] = cell.good_for_step;
    factory_parts[cell.y][cell.x] = cell.factory_part;
    data.cells.push_back(cell);
  }
  return true;
}

bool SaveSystem::ReadPlayer(std::istream& in, GameSaveData& data,
        const std::vector<std::vector<bool>>& passable,
        std::vector<std::vector<bool>>& occupied) const{
  std::string tag;
  PlayerData& p = data.player;
  if (!(in >> tag >> p.health >> p.max_health >> p.attack >> p.energy >>
        p.max_energy >> p.quantity_for_next_rank >> p.rank >> p.experience >>
        p.x >> p.y >> p.speed >> p.max_speed >> p.vision_distance) ||
      tag != "PLAYER") {
    return false;
  }

  if (p.max_health <= 0 || p.health <= 0 || p.health > p.max_health) {
    return false;
  }
  if (p.attack < 0 || p.max_energy < 0 || p.energy < 0 ||
      p.energy > p.max_energy) {
    return false;
  }
  if (p.quantity_for_next_rank <= 0 || p.rank < 1 || p.experience < 0 ||
      p.experience >= p.quantity_for_next_rank) {
    return false;
  }
  if (p.x < 0 || p.x >= data.field_length || p.y < 0 ||
      p.y >= data.field_height) {
    return false;
  }
  if (p.max_speed <= 0 || p.speed < 0 || p.speed > p.max_speed ||
      p.vision_distance < 0) {
    return false;
  }
  if (!passable[p.y][p.x]) return false;
  occupied[p.y][p.x] = true;

  size_t ab_count = 0;
  if (!(in >> tag >> ab_count) || tag != "PLAYER_ABILITIES") return false;
  if (ab_count > kPlayerAbilitiesCount) return false;

  std::set<size_t> used_abilities;
  for (size_t i = 0; i < ab_count; ++i) {
    size_t idx = 0;
    if (!(in >> idx) || idx >= kPlayerAbilitiesCount) return false;
    if (used_abilities.count(idx) > 0) return false;
    used_abilities.insert(idx);
    p.ability_indices.push_back(idx);
  }

  size_t st_count = 0;
  if (!(in >> tag >> st_count) || tag != "PLAYER_STATUSES") return false;
  if (st_count > kMaxRobotStatuses) return false;

  std::set<std::string> used_statuses;
  for (size_t i = 0; i < st_count; ++i) {
    StatusData status;
    if (!ReadStatus(in, status)) return false;
    if (used_statuses.count(status.name) > 0) return false;
    used_statuses.insert(status.name);
    p.statuses.push_back(status);
  }
  return true;
}

bool SaveSystem::ReadAiRobots(std::istream& in,
    const std::string& expected_tag, int length,int height,
    const std::vector<std::vector<bool>>& passable,
    std::vector<std::vector<bool>>& occupied,
    std::vector<AiRobotData>& out_robots) const{
  std::string tag;
  size_t count = 0;
  if (!(in >> tag >> count) || tag != expected_tag) return false;
  if (count > static_cast<size_t>(length) * height) return false;

  out_robots.reserve(count);
  for (size_t i = 0; i < count; ++i) {
    AiRobotData r;
    size_t st_count = 0;
    if (!(in >> r.health >> r.max_health >> r.attack >> r.energy >>
          r.max_energy >> r.x >> r.y >> r.speed >> r.max_speed >>
          r.vision_distance >> r.ability >> st_count)) {
      return false;
    }
    if (r.max_health <= 0 || r.health < 0 || r.health > r.max_health) {
      return false;
    }
    if (r.attack < 0 || r.max_energy < 0 || r.energy < 0 ||
        r.energy > r.max_energy) {
      return false;
    }
    if (r.x < 0 || r.x >= length || r.y < 0 || r.y >= height) return false;
    if (r.max_speed < 0 || r.speed < 0 || r.speed > r.max_speed ||
        r.vision_distance < 0) {
      return false;
    }
    if (!IsValidAiAbility(r.ability) || st_count > kMaxRobotStatuses) {
      return false;
    }

    std::set<std::string> used_statuses;
    for (size_t s = 0; s < st_count; ++s) {
      StatusData status;
      if (!ReadStatus(in, status)) return false;
      if (used_statuses.count(status.name) > 0) return false;
      used_statuses.insert(status.name);
      r.statuses.push_back(status);
    }

    if (r.health > 0) {
      if (!passable[r.y][r.x] || occupied[r.y][r.x]) return false;
      occupied[r.y][r.x] = true;
    }
    out_robots.push_back(r);
  }
  return true;
}

bool SaveSystem::ReadFactories(
    std::istream& in, int length, int height,
    const std::vector<std::vector<bool>>& passable,
    const std::vector<std::vector<int>>& factory_parts,
    const std::vector<std::vector<bool>>& occupied,
    std::vector<FactoryData>& out_factories) const {
  std::string tag;
  size_t count = 0;
  if (!(in >> tag >> count) || tag != "FACTORIES") return false;
  if (count > static_cast<size_t>(length)*height/4) return false;

  std::vector<std::vector<bool>> used_factory(
      height, std::vector<bool>(length, false));
  out_factories.reserve(count);

  for (size_t i = 0; i < count; ++i) {
    FactoryData f;
    if (!(in >> f.x >> f.y >> f.interval_spawn >> f.turns_until_spawn >>
          f.template_health >> f.template_max_health >> f.template_attack >>
          f.template_energy >> f.template_max_energy >> f.template_exp_next >>
          f.template_speed >> f.template_max_speed >> f.template_vision)) {
      return false;
    }
    if (f.x < 0 || f.x + 1 >= length || f.y < 0 || f.y + 1 >= height) {
      return false;
    }
    if (f.interval_spawn <= 0 || f.turns_until_spawn < 0 ||
        f.turns_until_spawn > f.interval_spawn) {
      return false;
    }
    if (f.template_max_health <= 0 || f.template_health <= 0 ||
        f.template_health > f.template_max_health || f.template_attack < 0 ||
        f.template_max_energy < 0 || f.template_energy < 0 ||
        f.template_energy > f.template_max_energy || f.template_exp_next < 0 ||
        f.template_max_speed < 0 || f.template_speed < 0 ||
        f.template_speed > f.template_max_speed || f.template_vision < 0) {
      return false;
    }

    int coords[4][3] = {{f.x, f.y, 1},
                        {f.x + 1, f.y, 2},
                        {f.x, f.y + 1, 3},
                        {f.x + 1, f.y + 1, 4}};
    for (int k = 0; k < 4; ++k) {
      int cx = coords[k][0];
      int cy = coords[k][1];
      int part = coords[k][2];
      if (passable[cy][cx] || occupied[cy][cx] || used_factory[cy][cx] ||
          factory_parts[cy][cx] != part) {
        return false;
      }
      used_factory[cy][cx] = true;
    }
    out_factories.push_back(f);
  }
  return true;
}

bool SaveSystem::LoadFromFile(const std::string& file_path,
                              GameSaveData& out_data) const {
  std::ifstream file(file_path);
  if (!file.is_open()) return false;

  GameSaveData temp;
  std::string tag;

  if (!(file >> tag >> temp.mode) || tag != "MODE" ||
      !IsValidMode(temp.mode)) {
    return false;
  }
  if (!(file >> tag >> temp.level) || tag != "LEVEL" || temp.level < 1) {
    return false;
  }
  if (!(file >> tag >> temp.field_length >> temp.field_height >>
        temp.render_mode) ||
      tag != "FIELD") {
    return false;
  }
  if (temp.field_length < kMinFieldSize || temp.field_length > kMaxFieldSize ||
      temp.field_height < kMinFieldSize || temp.field_height > kMaxFieldSize ||
      temp.render_mode < 0 || temp.render_mode > kMaxRenderMode) {
    return false;
  }

  std::vector<std::vector<bool>> passable(temp.field_height, 
                    std::vector<bool>(temp.field_length, true));
  std::vector<std::vector<int>> factory_parts(temp.field_height, 
                    std::vector<int>(temp.field_length, -1));
  std::vector<std::vector<bool>> occupied(temp.field_height,
                     std::vector<bool>(temp.field_length, false));

  if (!ReadCells(file, temp, passable, factory_parts)) return false;

  if (!(file >> tag) || tag != "ABILITIES_UPGRADES") return false;
  temp.ability_upgrades.resize(kPlayerAbilitiesCount);
  for (size_t i = 0; i < kPlayerAbilitiesCount; ++i) {
    if (!(file >> temp.ability_upgrades[i]) ||
        temp.ability_upgrades[i] < 0 ||
        temp.ability_upgrades[i] > kMaxUpgradeCount) {
      return false;
    }
  }

  if (!ReadPlayer(file, temp, passable, occupied)) return false;
  if (!ReadAiRobots(file, "ENEMIES", temp.field_length, temp.field_height,
                    passable, occupied, temp.enemies)) {
    return false;
  }
  if (!ReadAiRobots(file, "FRIENDS", temp.field_length, temp.field_height,
                    passable, occupied, temp.friends)) {
    return false;
  }
  if (!ReadFactories(file, temp.field_length, temp.field_height, passable,
                     factory_parts, occupied, temp.factories)) {
    return false;
  }

  std::string extra;
  if (!(file >> tag) || tag != "END_SAVE" || (file >> extra)) return false;

  out_data = temp;
  return true;
}