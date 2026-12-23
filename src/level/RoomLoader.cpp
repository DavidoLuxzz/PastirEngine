#include <level/RoomLoader.hpp>
#include <fstream>
#include <string>
#include <sstream>
#include <filesystem>
#include <iostream>
#include <level/Room.hpp>
#include <colors.h>
#include <asset_manager.hpp>
#include <game/game.hpp>
#include <level/Room2Controller.hpp>
#include <level/Room0Controller.hpp>
#include <components/utility.hpp>

namespace room_loader {
    Room room;
} // namespace room_loader


void __lvl_loader_nonobject(const std::string& line) {
    if (line.starts_with("box ")) {
        std::istringstream _l(line);
        std::string token;
        std::getline(_l, token, ' '); // skip first
        
        std::getline(_l, token, ' ');
        room_loader::room.bounds.size.x = std::stoi(token);
        std::getline(_l, token, ' ');
        room_loader::room.bounds.size.y = std::stoi(token);
    } else if (line.starts_with("area ")) {
        int index = 3;
        while (line[++index]==' ');
        room_loader::room.areaName = line.substr(index);
        index = room_loader::room.areaName.size();
        while (room_loader::room.areaName[--index]==' ');
        room_loader::room.areaName = room_loader::room.areaName.substr(0,index+1);
    } else if (line.starts_with("ctl ")) {
        if (line[4]=='2') room_loader::room.controllers.push_back(std::make_unique<Room2Controller>());
        else if (line[4]=='0') room_loader::room.controllers.push_back(std::make_unique<Room0Controller>());
    }
}

int __lvl_loader_load(const std::string& filepath) {
    std::ifstream file(filepath);

    room_loader::room.objects.clear();
    // for (int i=0; i<room_loader::room.controllers.size(); i++)
    //     room_loader::room.controllers[i].reset();
    room_loader::room.controllers.clear();
    
    std::string line;
    while (std::getline(file, line)) {
        if (!std::isdigit(line[0])){
            // std::cout << line << std::endl;
            __lvl_loader_nonobject(line);
            continue;
        }
        std::istringstream _l(line);
        Drawable::DrawableData data = DRAWABLE_DEFAULT_DATA; int index=0;
        std::string token;
        while (std::getline(_l, token, ' ')) {
            if (index>=Drawable::COMPONENT_COUNT) break;
            if (token.length()<=0) continue;
            try {
                data[index++] = std::stoi(token);
            } catch (const std::exception& e) {
                std::cout << "Greska: " << e.what() << std::endl;
                std::cout << "line = " << line << std::endl;
                std::cout << "token = " << token << std::endl;
                std::cout << "index = " << index << std::endl;
                std::cout << "token.len = " << token.length() << std::endl;
            }
        }
        room_loader::room.objects.push_back(data);
        //printf("Loaded object: %d %d 16x16\n", data[Drawable::COMP_X], data[Drawable::COMP_Y]);
        //break;
    }

    file.close();

    return 0;
}

// ### ENTITIES ### //
int __lvl_loader_ent(const std::string& filepath, unsigned int roomID) {
    std::ifstream file(filepath);

    room_loader::room.entities.clear();
    
    std::string line;
    while (std::getline(file, line)) {
        if (!std::isdigit(line[0])) continue;

        std::istringstream _l(line);

        StaticEntity::EntityData data = DEFAULT_ENTITY_DATA; int index=0;

        std::string token;
        while (std::getline(_l, token, ' ')) {
            if (index>=StaticEntity::COMPONENT_COUNT) break;
            if (token.length()<=0) continue;
            try {
                data[index++] = std::stoi(token);
            } catch (const std::exception& e) {
                std::cout << "Greska: " << e.what() << std::endl;
                std::cout << "line = " << line << std::endl;
                std::cout << "token = " << token << std::endl;
                std::cout << "index = " << index << std::endl;
                std::cout << "token.len = " << token.length() << std::endl;
            }
        }
        if (data[StaticEntity::COMP_ROOM] == roomID) {
            room_loader::room.entities.push_back(data);
            // printf("(%d) Loaded object: %d %d\n", roomID, data[StaticEntity::COMP_X], data[StaticEntity::COMP_Y]);
        }
        //break;
    }

    file.close();

    return 0;

}

int room_loader::load(unsigned int roomID) {
    std::string filepath = assman::getasset("rooms/"+std::to_string(roomID) + ".txt");
    if (!std::filesystem::exists(filepath)) {
        fprintf(stderr, "<%sROOMLOADER%s> Room %u doesn't exists. path=%s\n",TERMINAL_COLOR_RED_BOLD,TERMINAL_COLOR_RESET, roomID, filepath.c_str());
        return -1;
    }
    __lvl_loader_ent(ENTITIES_FILE, roomID);
    // printf("<LVLLOADER> Loading room %u path=%s\n", roomID, filepath.c_str());
    return __lvl_loader_load(filepath);
}

void room_loader::swapData(Room& _room) {
    _room.objects.swap(room.objects);
    _room.entities.swap(room.entities);
    _room.controllers.swap(room.controllers);
    _room.areaName = room.areaName;
    _room.bounds = room.bounds;
}
