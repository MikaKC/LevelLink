#include "link_ui_impl.h"

#include "linking_manager.h"
#include "level_downloader.h"

#include "node_ids.h"
#include "types.h"

#include "../utils/utils.h"

#include "../third_party/editor_ids.h"

namespace ll {

bool LinkUIImpl::Initialize(CCLayer* self, GJGameLevel* level) {
    int levelID = ll::Utils::GetLevelID(level);
    if(levelID == -1) return false;
    
    LevelLinkData linkData = this->LoadData(levelID);
    LinkingManager::Get().SetCurrentData(linkData);
    
    this->_parent = self;
    this->_level = level;

    this->_ID = levelID;

    this->CreateUI();
    this->UpdateLayout();
    
    self->addChild(this->Menu, 10);
        
    this->UpdateVisibility(this->_dataExists);

    return true;
}

LevelLinkData LinkUIImpl::LoadData(int ID) {
    std::optional<LevelLinkData> dirtyData = LinkingManager::Get().GetLinkForID(ID);
    LevelLinkData data = dirtyData.value_or(LevelLinkData{});

    this->_dataExists = dirtyData != std::nullopt;

    geode::log::debug("DExists: {}", this->_dataExists);

    return data;
}

void LinkUIImpl::CreateUI() {
    bool useTextButtons = Mod::get()->getSettingValue<bool>("use-text-buttons");
    
    auto CreateTextButtons = [&](const char* sprite, const std::string_view alias) -> CCNode* {
        CCNode* out = nullptr;
        if(useTextButtons) out = this->CreateCircleButton(alias);
        else out = CCSprite::createWithSpriteFrameName(sprite);

        if(!out) {
            geode::log::error("Failed to get sprite for button!");
            return nullptr;
        }

        return out;
    };

    CCNode* modal_spr = CreateTextButtons("gj_linkBtn_001.png", "Link");
    if(!useTextButtons) modal_spr->setScale(1.25f);

    this->CreateLinkBtn = CCMenuItemSpriteExtra::create(
        modal_spr,
        this->_parent,
        NULL
    );

    this->CreateLinkBtn->setID(NodeIDS::Navigation::Link);

    CCNode* open_spr = CreateTextButtons("GJ_playBtn2_001.png", "Open");
    if(!useTextButtons) open_spr->setScale(0.6f);

    this->OpenLinkBtn = CCMenuItemSpriteExtra::create(
        open_spr,
        this->_parent,
        NULL
    );
    this->OpenLinkBtn->setID(NodeIDS::Navigation::Open);

    CCNode* unlink_spr = CreateTextButtons("gj_linkBtnOff_001.png", "Unlk");
    
    this->BreakLinkBtn = CCMenuItemSpriteExtra::create(
        unlink_spr,
        this->_parent,
        NULL
    );
    this->BreakLinkBtn->setID(NodeIDS::Navigation::Break);
    
    this->Menu = CCMenu::create();
    this->Menu->setID(NodeIDS::Navigation::Menu);

    if(this->CreateLinkBtn) this->Menu->addChild(this->CreateLinkBtn);
    if(this->OpenLinkBtn) this->Menu->addChild(this->OpenLinkBtn);
    if(this->BreakLinkBtn) this->Menu->addChild(this->BreakLinkBtn);
}

void LinkUIImpl::UpdateLayout() {
    const bool useTextButtons = Mod::get()->getSettingValue<bool>("use-text-buttons");

    float btnWidth = this->OpenLinkBtn->getScaledContentWidth();
    float btnHeight = this->OpenLinkBtn->getScaledContentHeight();
    
    float menuWidth = btnWidth;
    float menuHeight = btnHeight * 2;

    this->Menu->setContentSize(CCSize {
        menuWidth,
        menuHeight
    });

    this->CreateLinkBtn->setPosition(CCPoint {
        this->Menu->getScaledContentSize().width / 2,
        this->Menu->getScaledContentSize().height / 2
    });

    if(useTextButtons) {
        float btnX = menuWidth / 2;
        float btnY = menuHeight / 4;

        this->OpenLinkBtn->setPosition(CCPoint {
            btnX,
            btnY * 3.f
        });

        this->BreakLinkBtn->setPosition(CCPoint {
            btnX,
            btnY,
        });
    } else {
        const float middle_padding = 5.f;
        this->OpenLinkBtn->setPosition(CCPoint {
            menuWidth / 2,
            menuHeight / 2 + (this->BreakLinkBtn->getScaledContentHeight() / 2) + middle_padding 
        });

        this->BreakLinkBtn->setPosition(CCPoint {
            menuWidth / 2,
            menuHeight / 2 - (this->BreakLinkBtn->getScaledContentHeight() / 2) - middle_padding
        });
    }
}

void LinkUIImpl::UpdateVisibility(bool visible) {
    // I'm lazy
    this->_dataExists = visible;

    if(this->OpenLinkBtn) {
        this->OpenLinkBtn->setEnabled(this->_dataExists);
        this->OpenLinkBtn->setVisible(this->_dataExists);
    }

    if(this->BreakLinkBtn) {
        this->BreakLinkBtn->setEnabled(this->_dataExists);
        this->BreakLinkBtn->setVisible(this->_dataExists);
    }

    if(this->_dataExists) {
        if(!this->CreateLinkBtn) return;
        
        this->CreateLinkBtn->setPosition({
            this->OpenLinkBtn->getPositionX() + (this->OpenLinkBtn->getScaledContentWidth() / 2),
            this->OpenLinkBtn->getPositionY() + (this->OpenLinkBtn->getScaledContentHeight() / 2),
        });

        this->CreateLinkBtn->setScale(0.5f);
        // So the animation doesn't scale like crazy
        this->CreateLinkBtn->m_baseScale = 0.5f; 
    } else {
        if(!this->CreateLinkBtn) return;

        this->CreateLinkBtn->setPosition({
            this->Menu->getScaledContentWidth() / 2,
            this->Menu->getScaledContentHeight() / 2,
        });

        this->CreateLinkBtn->setScale(1.f);
        this->CreateLinkBtn->m_baseScale = 1.f;
    }
}

void LinkUIImpl::BreakBtnCallback() {
    LinkingManager::Get().BreakLink(this->_ID);
    
    FLAlertLayer::create(
        "Success", 
        "Broke <cy>link</c> successfully!", 
        "Ok"
    )->show();
    
    LinkingManager::Get().ClearCurrentData();
    
    this->UpdateVisibility(false);
}

CircleButtonSprite* LinkUIImpl::CreateCircleButton(const std::string_view text) {
    return CircleButtonSprite::create(
        CCLabelBMFont::create(text.data(), "bigFont.fnt"),
        CircleBaseColor::Green,
        CircleBaseSize::Medium
    );
}

}