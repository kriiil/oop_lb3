#include "visual_config.h"

#include <fstream>

VisualConfig::VisualConfig(bool use_file, const std::string& file_path) {
    if (!use_file) return;

    std::ifstream file(file_path);
    if (!file.is_open()) return;

    int mode = 0;
    std::string entity;
    std::string symbol;
    std::string color_name;

    while (file >> mode >> entity >> symbol >> color_name) {
        if (mode < 0 || mode > 3) continue;
        if (symbol == "SPACE") symbol = " ";
        rules_.push_back({mode, entity, {symbol, ParseColor(color_name)}});
    }
}

VisualConfig::EntityVisual VisualConfig::GetDefaultVisual(
    const std::string& entity, int mode) const {
    if (entity == "FOG") return {"???", ""};
    if (entity == "FACTORY_1") return {"/--", ""};
    if (entity == "FACTORY_2") return {"--\\", ""};
    if (entity == "FACTORY_3") return {"|R|", ""};
    if (entity == "FACTORY_4") return {"|F|", ""};
    if (entity == "WALL") return {"#", (mode == 2) ? "\033[1;33m" : ""};
    if (entity == "PLAYER") return {"P", ""};
    if (entity == "FRIEND") return {"F", ""};
    if (entity == "ENEMY") return {"E", (mode == 1) ? "\033[1;31m" : ""};
    if (entity == "STATUS") {
    return (mode == 3) ? EntityVisual{"S", "\033[1;36m"}:EntityVisual{" ", ""};
  }
  return {" ", ""};
}

std::string VisualConfig::ParseColor(const std::string& color_name) const {
    if (color_name == "RED") return "\033[1;31m";
    if (color_name == "GREEN") return "\033[1;32m";
    if (color_name == "YELLOW") return "\033[1;33m";
    if (color_name == "BLUE") return "\033[1;34m";
    if (color_name == "MAGENTA") return "\033[1;35m";
    if (color_name == "CYAN") return "\033[1;36m";
    if (color_name == "WHITE") return "\033[1;37m";
  return "";
}

VisualConfig::EntityVisual VisualConfig::GetVisual(const std::string& entity,
                                                   int mode) const {
  for (const Rule& rule: rules_){
    if (rule.mode ==mode && rule.entity == entity) {
      return rule.visual;
    }
  }
  return GetDefaultVisual(entity, mode);
}