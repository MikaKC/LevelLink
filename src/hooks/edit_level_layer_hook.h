#pragma once

#include <Geode/Geode.hpp>
#include <Geode/modify/EditLevelLayer.hpp>
using namespace geode::prelude;

#include "../core/types.h"
#include "../core/link_ui_impl.h"

namespace ll {

class $modify(EditLevelLayerHook, EditLevelLayer) {
    struct Fields {
        std::unique_ptr<ll::LinkUIImpl> _ui{};
    };
    
    bool init(GJGameLevel*);
    
    void OnModalBtnPressed(CCObject* obj);
    void OnOpenBtnPressed(CCObject* obj);
    void OnUnlinkBtnPressed(CCObject* obj);
};

}
