#include "types.h"

namespace ll {

LevelType LevelTypeFromString(std::string_view str) {
    if(str.compare("editor") == 0) return LevelType::Editor;
    else if(str.compare("online") == 0) return LevelType::Online;
    
    return LevelType::Undefined;
}

// Lower since capitals are annoying
std::string level_type_to_str(LevelType type) {
    switch(type) {
        case LevelType::Editor: return "editor";
        case LevelType::Online: return "online";
    }

    return "undefined";
}

}