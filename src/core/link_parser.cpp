#include "link_parser.h"
#include "../utils/utils.h"

#include <Geode/Geode.hpp>

#include <sstream>

namespace ll::Parser {

std::vector<LevelLinkData> LoadLinks(const std::string& link_data) {
    std::vector<LevelLinkData> ret{};
    std::string link = link_data;

    const size_t fileStartLen = Parser::FileStart.length();
    bool isValidData = false;
    if(link.compare(0, fileStartLen, Parser::FileStart.data()) == 0) isValidData = true;
    
    if(!isValidData) {
        geode::log::error("Link data is invalid!");
        geode::Mod::get()->setSavedValue<std::string>("level_links", std::string{ ll::Parser::FileStart });
        return ret;
    }

    link = link.erase(0, fileStartLen);

    std::vector<std::string> links = ll::Utils::SplitStringByDelim(link, Parser::DefinitionSeparator);

    if(links.empty()) {
        return ret;
    }

    for(std::string& l : links) {
        LevelLinkData current_link = ll::Parser::LoadLink(l);
        ret.push_back(current_link);
    }

    return ret;
}

LevelLinkData LoadLink(const std::string& link) {
    std::vector<std::string> components = ll::Utils::SplitStringByDelim(link, Parser::ArgumentSeparator);
    
    LevelLinkData ret{};
    geode::Result<int> linkID = geode::utils::numFromString<int>(components[0]);
    if(!linkID.isOk()) {
        geode::log::error("Failed to parse linkID");
        return {};
    }

    ret.LinkID = linkID.unwrap();

    for(size_t i = 0; i < 2; ++i) {
        geode::Result<int> levelID = geode::utils::numFromString<int>(components[1 + i * 2]);
        if(!levelID.isOk()) {
            geode::log::error("Failed to parse linkID");
            return {};
        }
    
        ret.Levels[i].ID = levelID.unwrap();
    
        geode::Result<int> levelType = geode::utils::numFromString<int>(components[2 + i * 2]);
        if(!levelType.isOk()) {
            geode::log::error("Failed to parse linkID");
            return {};
        }
    
        ret.Levels[i].type = (LevelType)levelType.unwrap();
    }

    return ret;
}

std::string SaveLink(const LevelLinkData& link) {
    std::stringstream out{};
    
    auto PushArgument = [](std::stringstream& o, const std::string& v, bool end_def = false) -> void {
        const char delimitor = (!end_def) ? Parser::ArgumentSeparator : Parser::DefinitionSeparator;
        o << v;
        o << delimitor;
    };

    std::string linkID = geode::utils::numToString<int>(link.LinkID);
    PushArgument(out, linkID);

    for(size_t i = 0; i < link.Levels.size(); ++i) {
        const auto& level = link.Levels[i];

        bool place_definition_separator = i == (link.Levels.size() - 1); 

        std::string level_id = geode::utils::numToString<int>(level.ID);
        std::string level_type = geode::utils::numToString<int>((int)level.type);

        PushArgument(out, level_id);
        PushArgument(out, level_type, place_definition_separator);
    }
    
    return out.str();
}

std::string SaveLinks(const std::vector<LevelLinkData>& link_data) {
    std::stringstream out{};
    out << Parser::FileStart;

    for(const LevelLinkData& data : link_data) {
        std::string def = ll::Parser::SaveLink(data);
        out << def;
    }

    return out.str();
}

}