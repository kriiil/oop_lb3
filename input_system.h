#ifndef INPUT_SYSTEM_H
#define INPUT_SYSTEM_H
#include <map>
#include <string>

enum class Command{
    MoveUp,
    MoveDown,
    MoveLeft,
    MoveRight,
    UseAbility, 
    ToggleRender,
    Save,
    Load, 
    Quit,
    None
};

class InputSystem{
    public:
      InputSystem();
      bool LoadConfig(const std::string& file_path);
      char GetRawKey() const;
      Command GetKey() const; 
    private:
      std::map<char , Command> key_to_command_;
      const size_t kCommandsCount = 9;
      void SetDefaultConrtols(); 
      Command ParseCommandName(const std::string& name) const; 
};


#endif