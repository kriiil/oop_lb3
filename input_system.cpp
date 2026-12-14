#include <conio.h>
#include <cctype>
#include <fstream>
#include <set>
#include "input_system.h"

InputSystem::InputSystem(){
    SetDefaultConrtols();
}

void InputSystem::SetDefaultConrtols(){
    key_to_command_.clear(); 
    key_to_command_['w'] = Command::MoveUp; 
    key_to_command_['a'] = Command::MoveLeft; 
    key_to_command_['s'] = Command::MoveDown; 
    key_to_command_['d'] = Command::MoveRight;
    key_to_command_['e'] = Command::UseAbility;
    key_to_command_['m'] = Command::ToggleRender;
    key_to_command_['k'] = Command::Save;
    key_to_command_['l'] = Command::Load;
    key_to_command_['q'] = Command::Quit;
}

Command InputSystem::GetKey() const{
    char key = _getch();
    key = std::tolower(key); 
    auto it = key_to_command_.find(key); 
    if (it != key_to_command_.end()) {return it->second;}
    else {return Command::None;} 
}

Command InputSystem::ParseCommandName(const std::string& name) const{
    const std::map<std::string, Command> kNameCommand = {
        {"MOVE_UP", Command::MoveUp},
        {"MOVE_DOWN", Command::MoveDown}, 
        {"MOVE_LEFT", Command::MoveLeft}, 
        {"MOVE_RIGHT", Command::MoveRight}, 
        {"SAVE", Command::Save},
        {"QUIT", Command::Quit}, 
        {"ABILITY", Command::UseAbility}, 
        {"LOAD", Command::Load}, 
        {"RENDER", Command::ToggleRender}
    };
    auto it = kNameCommand.find(name); 
    if (it!= kNameCommand.end()) {return it->second; }
    else {return Command::None; }
} 

char InputSystem::GetRawKey() const{
    return _getch(); 
}

bool InputSystem::LoadConfig(const std::string& file_path){
    std::ifstream file(file_path);
    if (!file.is_open()){
        SetDefaultConrtols();
        return false; 
    }
    std::map<char, Command> temp_map; 
    std::set <Command> used_commands; 
    std::string cmd_name; 
    std::string key_str;
    while (file >> cmd_name >> key_str){
        Command cmd = ParseCommandName(cmd_name); 
        if (cmd == Command::None || key_str.size() != 1){
            SetDefaultConrtols(); 
            return false; 
        }
        char key = std::tolower(key_str[0]); 
        if (temp_map.count(key) > 0 || used_commands.count(cmd) > 0){
            SetDefaultConrtols();
            return false;
        } 
        temp_map[key] = cmd; 
        used_commands.insert(cmd); 
    }
    if (used_commands.size() != kCommandsCount){
        SetDefaultConrtols(); 
        return false; 
    }
    key_to_command_ = temp_map; 
    return true; 

}