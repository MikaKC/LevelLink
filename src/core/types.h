#pragma once

#include <string>
#include <string_view>

#include <array>

namespace ll {

// We could realistcally use RobTop's enum (GJLevelType)
enum class LevelType {
    Undefined = -1,
    Editor = 0,
    Online = 1,
};

LevelType LevelTypeFromString(std::string_view str);
std::string StringFromLevelType(LevelType type);

// I lowkey thought I was tuff when I wrote typedef struct
// as if I was a real C dev but I was lowkey larping
struct LevelData {
    int ID{ -1 };
    LevelType type{ LevelType::Undefined }; // Target level's type (editor or not)
};

struct LevelLinkData {
    int LinkID{ -1 }; // Unique id for level link
    std::array<LevelData, 2> Levels{}; // Linked levels
};

}