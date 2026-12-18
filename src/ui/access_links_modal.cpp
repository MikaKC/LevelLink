#include "access_links_modal.h"

#include "../core/link_ui_impl.h"
#include "../core/level_downloader.h"

#include "../utils/utils.h"

#include "../third_party/editor_ids.h"

namespace ll {

MultiLinkModal::MultiLinkModal(GJGameLevel* level, const LevelLinkData& data) {
    this->_linkData = data;
    this->_level = level;
}

MultiLinkModal::~MultiLinkModal() { }

void MultiLinkModal::SetupModal() {
    this->_levelList = ScrollLayer::create(
        { 200, 100 }
    );

    // this->m_level_list->setID(LL_ID_MODAL_SCROLL);

    this->_levelList->setPosition(CCPoint {
        (this->m_mainLayer->getScaledContentSize().width / 2) - (this->_levelList->getScaledContentSize().width / 2),
        (this->m_mainLayer->getScaledContentSize().height / 2) - (this->_levelList->getScaledContentSize().height / 2) - 10
    });

    /* Credit: https://github.com/Fleeym/jukebox/blob/main/jukebox/jukebox/ui/list/nong_list.cpp */
    this->_levelList->m_contentLayer->setLayout(geode::SimpleColumnLayout::create()
                                        ->setMainAxisDirection(AxisDirection::TopToBottom)
                                        ->setMainAxisAlignment(MainAxisAlignment::Start)
                                        ->setMainAxisScaling(AxisScaling::Grow)
                                        ->ignoreInvisibleChildren(false));

    this->m_mainLayer->addChild(this->_levelList, 5);

    for(const auto& level : this->_linkData.Levels) {
        if(level.ID == ll::Utils::GetLevelID(this->_level)) continue;
        
        CustomLevelCell* cl = this->CreateLevelCell(level);
        this->_levelList->m_contentLayer->addChild(cl);
    }

    this->_levelList->m_contentLayer->updateLayout();
}

void MultiLinkModal::OnSelectPressed(GJGameLevel* level) {
    if(!level) {
        FLAlertLayer::create(
            "Error", 
            "Failed to open level for an <cr>unknown</c> reason!", 
            "Ok"
        )->show();
        return;
    }

    if(level->m_levelType == GJLevelType::Editor) {
        CCDirector::sharedDirector()->replaceScene(
            CCTransitionFade::create(
                0.5f, 
                EditLevelLayer::scene(level)
            )
        );
    } else {
        CCDirector::sharedDirector()->replaceScene(
            CCTransitionFade::create(
                0.5f, 
                LevelInfoLayer::scene(level, false)
            )
        );
    }
}

CustomLevelCell* MultiLinkModal::CreateLevelCell(const LevelData& data) {
    GJGameLevel* level = nullptr;
    if(data.type == LevelType::Online) {
        LevelDownloader* ld = ll::LevelDownloader::create(data.ID);

        ld->SetCallback(
            [&](GJGameLevel* downloaded) -> void {
                level = downloaded;
            }
        );

        ld->Download();
    } else { // editor level
        level = EditorIDs::getLevelByID(data.ID);
    }

    return CustomLevelCell::create(level, this);
}

void MultiLinkModal::MoveScrollToTop() {
    this->_levelList->m_contentLayer->setPositionY(
        -this->_levelList->m_contentLayer->getScaledContentHeight() + 
        this->_levelList->getScaledContentHeight()
    );
}

MultiLinkModal* MultiLinkModal::create(GJGameLevel* level, const LevelLinkData& data) {
    MultiLinkModal* m = new (std::nothrow) MultiLinkModal(level, data);
    if(m && m->init("Links", CCSize{ 250, 160 })) {
        m->autorelease();
    } else {
        delete m;
        m = nullptr;
    }

    return m;
}

}