#pragma once

#include <Geode/Geode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
using namespace geode::prelude;

#include "../core/types.h"
#include "../core/link_ui_impl.h"

namespace ll {

class $modify(LevelInfoLayerHook, LevelInfoLayer) {
    struct Fields {
        std::unique_ptr<ll::LinkUIImpl> _ui{};
    };
    
    bool init(GJGameLevel* level, bool challenge);

    void OnModalBtnPressed(CCObject* obj);
    void OnOpenBtnPressed(CCObject* obj);
    void OnUnlinkBtnPressed(CCObject* obj);
};

}
