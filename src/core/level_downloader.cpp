#include "level_downloader.h"

namespace ll {

LevelDownloader::~LevelDownloader() {
    auto* glm = GameLevelManager::sharedState();
    if(glm->m_levelDownloadDelegate == this) glm->m_levelDownloadDelegate = nullptr;
}

bool LevelDownloader::init(int level_id) {
    if(!CCNode::init()) return false;

    this->_levelID = level_id;
    
    return true;
}

void LevelDownloader::levelDownloadFinished(GJGameLevel* level) {
    this->_callback(level);
    this->release();
}

void LevelDownloader::levelDownloadFailed(int response) {
    geode::log::warn("Level download failed with response code: %d", response);
    this->release();
}

void LevelDownloader::Download() {
    this->retain();
    
    if(this->CheckSavedLevels()) return;

    auto* glm = GameLevelManager::sharedState();
    glm->m_levelDownloadDelegate = this;
    glm->downloadLevel(this->_levelID, false, 0);

    return;
}

// The more you scroll the more the code goes downhill :sob:
bool LevelDownloader::CheckSavedLevels() {
    auto* glm = GameLevelManager::sharedState();
    cocos2d::CCArray* array = glm->getSavedLevels(false, 0);
    for(auto* level : CCArrayExt(array)) {
        GJGameLevel* real = static_cast<GJGameLevel*>(level);
        
        if(real->m_levelID == this->_levelID) {
            this->levelDownloadFinished(real);
            return true;
        }
    }
    return false;
}

void LevelDownloader::SetCallback(std::function<void(GJGameLevel*)> callback) {
    this->_callback = callback;
}

LevelDownloader* LevelDownloader::create(int level_id) {
    auto* downloader = new LevelDownloader;
    if(downloader && downloader->init(level_id)) {
        downloader->autorelease();
        return downloader;
    }
    return nullptr;
}


}