#ifndef UTILS_H
#define UTILS_H

#include <Geode/Geode.hpp>
using namespace geode::prelude;

namespace ll::Utils {

std::vector<GJGameLevel*> SearchLevels(const std::vector<GJGameLevel*>& levels, const std::string& match);
std::vector<std::string> SplitStringByDelim(const std::string& s, char delim);

/* Useful to abstract EditorIDs */
int GetLevelID(GJGameLevel* level);

}

#endif