#include "linking_manager.h"

#include "link_parser.h"

#define MOD Mod::get()

namespace ll {

LinkingManager::LinkingManager() {}

void LinkingManager::CreateLink(const LevelLinkData& data) {
    if(this->_data.empty()) {
        this->LoadLinks();
    }

    this->_data.push_back(data);

    this->SaveLinks();
}

void LinkingManager::UpdateLink(const LevelLinkData& data) {
    if(this->_data.empty()) {
        this->LoadLinks();
    }

    for(auto& link : this->_data) {
        if(link.LinkID == data.LinkID) {
            link = data;
            break;
        }
    }

    this->SaveLinks();
}

void LinkingManager::BreakLink(int levelID) {
    if(this->_data.empty()) {
        this->LoadLinks();
    }

    std::erase_if(this->_data, [&](const LevelLinkData& data) -> bool {
        return data.Levels[0].ID == levelID || data.Levels[1].ID == levelID;
    });

    this->SaveLinks();
}

std::optional<ll::LevelLinkData> LinkingManager::GetLinkForID(int levelID) {
    if(this->_data.empty()) {
        this->LoadLinks();
    }

    for(const auto& data : this->_data){ 
        for(const auto& link : data.Levels) {
            if(link.ID == levelID) return std::optional<LevelLinkData>(data);
        }
    }

    return std::nullopt;
}

const std::vector<ll::LevelLinkData>& LinkingManager::GetAllLinks() {
    if(this->_data.empty()) {
        this->LoadLinks();
    }
    
    return this->_data;
}

void LinkingManager::SetCurrentData(const ll::LevelLinkData& data) {
    this->_currentData = data;
}

void LinkingManager::ClearCurrentData() {
    this->_currentData = LevelLinkData{};
}

LevelLinkData& LinkingManager::GetCurrentData() {
    return this->_currentData;
}

void LinkingManager::LoadLinks() {
    std::string linkedLevelsStr = MOD->getSavedValue<std::string>("level_links", std::string{ ll::Parser::FileStart });

    this->_data = ll::Parser::LoadLinks(linkedLevelsStr);
}

void LinkingManager::SaveLinks() {
    std::string save = ll::Parser::SaveLinks(this->_data);
    MOD->setSavedValue("level_links", save);
}

size_t LinkingManager::GetHighestLinkID() {
    if(this->_data.empty()) {
        this->LoadLinks();
    }

    size_t lois = 0;
    for(const auto& link : this->_data) {
        lois = std::max(lois, (size_t)link.LinkID);
    }

    return lois;
}

LinkingManager& LinkingManager::Get() {
    static LinkingManager instance;
    return instance;
}

}