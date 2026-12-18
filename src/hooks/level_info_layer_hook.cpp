#include "level_info_layer_hook.h"

#include "../core/linking_manager.h"
#include "../core/level_downloader.h"

#include "../ui/level_link_modal.h"
#include "../ui/access_links_modal.h"

#include "../third_party/editor_ids.h"

#define MOD Mod::get()

namespace ll {

bool LevelInfoLayerHook::init(GJGameLevel* level, bool challenge) {
    if(!LevelInfoLayer::init(level, challenge)) return false;

    CCSize visible_size = CCDirector::get()->getVisibleSize();

    std::unique_ptr<LinkUIImpl>& ui = this->m_fields->_ui;
    ui = std::make_unique<LinkUIImpl>();
    
    if(!ui->Initialize(this, level)) return true;

    // TODO: Bind to the attempts/death tracker menu
    // CCNode* difficulty_sprite = this->m_difficultySprite;

    // ui->Menu->setPosition(CCPoint {
    //     difficulty_sprite->getPositionX() - 
    //     difficulty_sprite->getScaledContentSize().width - 
    //     (ui->Menu->getScaledContentSize().width / 2) - 
    //     10.f,
    //     visible_size.height / 2
    // });

    // Quirk of the ui system I implemented
    ui->CreateLinkBtn->setTarget(this, menu_selector(LevelInfoLayerHook::OnModalBtnPressed));
    ui->OpenLinkBtn->setTarget(this, menu_selector(LevelInfoLayerHook::OnOpenBtnPressed));
    ui->BreakLinkBtn->setTarget(this, menu_selector(LevelInfoLayerHook::OnUnlinkBtnPressed));

    return true;
}

void LevelInfoLayerHook::OnModalBtnPressed(CCObject* obj) {
    LevelLinkModal::create(this->m_level, this->m_fields->_ui.get())->show();
}

void LevelInfoLayerHook::OnOpenBtnPressed(CCObject* obj) {
    LevelLinkData curr = LinkingManager::Get().GetCurrentData();
    MultiLinkModal::create(this->m_level, curr)->show();
    // if(curr.links.size() <= 2) {
    //     ll::on_open_btn_pressed(this->m_level);
    // } else {
    //     MultiLinkModal::create(this->m_level, curr)->show();
    // }
}

void LevelInfoLayerHook::OnUnlinkBtnPressed(CCObject* obj) {
    this->m_fields->_ui->BreakBtnCallback();
}

}

