#ifndef LINK_UI_IMPL_H
#define LINK_UI_IMPL_H

#include <Geode/Geode.hpp>
using namespace geode::prelude;

#include "types.h"

// This is kind of dumb, but since hooked layers can't inherit (I never check if they could :sob:)
// we have to sort of make this impl class that handles everything graphical
namespace ll {

class LinkUIImpl final {
public:
    // Might have to change the case of these
    // variables as they read as functions
    CCMenuItemSpriteExtra* CreateLinkBtn{};
    CCMenuItemSpriteExtra* OpenLinkBtn{};
    CCMenuItemSpriteExtra* BreakLinkBtn{};

    CCMenu* Menu{};

public:
    bool Initialize(CCLayer* parent, GJGameLevel* level);

    void CreateUI();

    void UpdateLayout();
    void UpdateVisibility(bool visible);

    void BreakBtnCallback();

    // I don't even know what the point of ts function is
    CircleButtonSprite* CreateCircleButton(const std::string_view t);

private:
    LevelLinkData LoadData(int ID);

private:
    CCLayer* _parent{};
    geode::Ref<GJGameLevel> _level{};

    // Stored since ID is not always GJGameLevel::m_LevelID 
    int _ID{};

    bool _dataExists{ false };
};

}

#endif