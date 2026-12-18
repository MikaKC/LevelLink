#pragma once

#include <Geode/Geode.hpp>
using namespace geode::prelude;

#include <functional>

namespace ll {

// I'll have to check for any level downloading api from geode, cause this class sucks
class LevelDownloader : public cocos2d::CCNode, public LevelDownloadDelegate {
public:
    bool init(int level_id);

    void levelDownloadFinished(GJGameLevel* level) override;
    void levelDownloadFailed(int response) override;

    void Download();
    void SetCallback(std::function<void(GJGameLevel*)> callback);

    static LevelDownloader* create(int level_id);

private:
    LevelDownloader() = default;
    ~LevelDownloader();

    bool CheckSavedLevels();

private:
    int _levelID{};
    std::function<void(GJGameLevel*)> _callback{};
};

}