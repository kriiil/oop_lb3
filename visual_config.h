#ifndef VISUAL_CONFIG_H
#define VISUAL_CONFIG_H

#include <string>
#include <vector>

class VisualConfig{
 public:
    struct EntityVisual{
        std::string symbol;
        std::string color;
    };

    VisualConfig(bool use_file = false,
        const std::string& file_path = "visual_config.txt");

    EntityVisual GetVisual(const std::string& entity, int mode) const;

 private:
    struct Rule{
        int mode;
        std::string entity;
        EntityVisual visual;
    };

    std::vector<Rule> rules_;

    EntityVisual GetDefaultVisual(const std::string& entity, int mode) const;
    std::string ParseColor(const std::string& color_name) const;
};


#endif