#ifndef LINKING_MANAGER_H
#define LINKING_MANAGER_H

#include <Geode/Geode.hpp>
using namespace geode::prelude;

#include "types.h"

namespace ll {

class LinkingManager {
public:
    LinkingManager();
    ~LinkingManager() = default;

    void CreateLink(const LevelLinkData& data);
    void UpdateLink(const LevelLinkData& data);
    void BreakLink(int level_id);

    std::optional<ll::LevelLinkData> GetLinkForID(int level_id);
    const std::vector<ll::LevelLinkData>& GetAllLinks();

    void SetCurrentData(const ll::LevelLinkData& data);
    void ClearCurrentData();
    ll::LevelLinkData& GetCurrentData(); // Get currently loaded level link

    size_t GetHighestLinkID();

    static LinkingManager& Get(); // Get linking manager singleton

private:
    void LoadLinks(); // Fetch level links from disk (usually populate this->m_data)
    void SaveLinks(); // Save level links to disk

private:
    ll::LevelLinkData _currentData{}; // Currently loaded level link
    std::vector<ll::LevelLinkData> _data{}; // All level links
};

}

#endif