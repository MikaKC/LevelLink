#pragma once

/* Level link format:
 * Sample string: "lsta_12345,0,23456,1;"
 * ;     <- end current link
 * id,0  <- editor link
 * id,1  <- online link  
 */

#include "types.h"

#include <vector>
#include <string_view>

namespace ll::Parser {

static constexpr const char ArgumentSeparator{ ',' };
static constexpr const char DefinitionSeparator{ ';' };
static constexpr std::string_view FileStart{ "lsta_" };

std::vector<LevelLinkData> LoadLinks(const std::string& link_data);
LevelLinkData LoadLink(const std::string& link);

std::string SaveLinks(const std::vector<LevelLinkData>& link_data);
std::string SaveLink(const LevelLinkData& link);

}