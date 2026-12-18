#include "edit_level_layer_hook.h"

#include "../ui/level_link_modal.h"
#include "../ui/access_links_modal.h"

#include "../core/linking_manager.h"

#include "../third_party/editor_ids.h"

namespace ll {

bool EditLevelLayerHook::init(GJGameLevel* level) {
    if(!EditLevelLayer::init(level)) return false;

    CCSize visible_size = CCDirector::get()->getVisibleSize();
    std::unique_ptr<LinkUIImpl>& ui = this->m_fields->_ui;
    ui = std::make_unique<LinkUIImpl>();
    if(!ui->Initialize(this, level)) return true;

    // Wtf
    ui->Menu->removeFromParent();

    CCMenu* level_edit_menu = typeinfo_cast<CCMenu*>(this->getChildByID("level-edit-menu"));
    level_edit_menu->addChild(ui->Menu);
    level_edit_menu->updateLayout();

    // Idk
    ui->CreateLinkBtn->setTarget(this, menu_selector(EditLevelLayerHook::OnModalBtnPressed));
    ui->OpenLinkBtn->setTarget(this, menu_selector(EditLevelLayerHook::OnOpenBtnPressed));
    ui->BreakLinkBtn->setTarget(this, menu_selector(EditLevelLayerHook::OnUnlinkBtnPressed));
    
    return true;
}

void EditLevelLayerHook::OnOpenBtnPressed(CCObject* obj) {
    LevelLinkData curr = LinkingManager::Get().GetCurrentData();
    MultiLinkModal::create(this->m_level, curr)->show();
    // if(curr.links.size() <= 2) {
    //     ll::on_open_btn_pressed(this->m_level);
    // } else {
    //     MultiLinkModal::create(this->m_level, curr)->show();
    // }
}

void EditLevelLayerHook::OnModalBtnPressed(CCObject* obj) {
    LevelLinkModal::create(this->m_level, this->m_fields->_ui.get())->show();
}

void EditLevelLayerHook::OnUnlinkBtnPressed(CCObject* obj) {
    this->m_fields->_ui->BreakBtnCallback();
}

}