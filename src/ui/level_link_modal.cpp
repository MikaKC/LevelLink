#include "level_link_modal.h"

#include "custom_level_cell.h"
#include "content_size_action.h"

#include "../core/node_ids.h"
#include "../core/linking_manager.h"

#include "../third_party/editor_ids.h"

namespace ll {

LevelLinkModal::LevelLinkModal(GJGameLevel* current_level, LinkUIImpl* layer_ui, Page landing) 
    : _parentUI(layer_ui), _currentLevel(current_level), _page(landing) { }

LevelLinkModal::~LevelLinkModal() {
    GameLevelManager* glm = GameLevelManager::sharedState();
    if(glm->m_levelManagerDelegate == this) glm->m_levelManagerDelegate = nullptr;
}

void LevelLinkModal::SetupModal() {
    this->SetupModalUI();
}

void LevelLinkModal::SetupModalUI() {
    /* Link btn */
    ButtonSprite* link_spr = ButtonSprite::create(
        "Link", 
        "goldFont.fnt",
        "GJ_button_01.png"
    );

    CCMenuItemSpriteExtra* link_btn = CCMenuItemSpriteExtra::create(
        link_spr,
        this,
        menu_selector(LevelLinkModal::OnLinkBtnPressed)
    );

    link_btn->setID(NodeIDS::Modal::Link);

    this->m_buttonMenu->addChild(link_btn);
    link_btn->setPosition(CCPoint {
        m_buttonMenu->getScaledContentSize().width / 2,
        link_btn->getScaledContentHeight()
    });

    /* Link combo box */
    this->_type = LevelType::Undefined;

    this->_typeLabel = CCLabelBMFont::create("Level Type", "bigFont.fnt");
    this->m_mainLayer->addChild(this->_typeLabel, 3);
    this->_typeLabel->setScale(0.5f);

    this->_typeLabel->setID(NodeIDS::Modal::TypeLabel);

    this->_typeLabel->setPosition(CCPoint {
        this->m_mainLayer->getScaledContentSize().width / 4 - 10.f,
        (3.f * (this->m_mainLayer->getScaledContentSize().height / 4.f))
    });
    
    this->_combo = ComboBox::create();

    this->_combo->AddOption("Editor", (uint8_t)LevelType::Editor);
    this->_combo->AddOption("Online", (uint8_t)LevelType::Online);
    
    this->_combo->SetComboCallback(
        [this](uint8_t selected_id) -> void {
            LevelType selected_type = (LevelType)selected_id;
            if(selected_type == this->_type) return;

            switch(selected_type) {
                case LevelType::Editor:
                    this->OnEditorSelect();
                    break;
                case LevelType::Online:
                    this->OnOnlineSelect();
                    break;
                default:
                    break;
            }
        }
    );
    
    this->_combo->setID(NodeIDS::Modal::Combo);

    this->_combo->setPosition(CCPoint {
        (this->m_mainLayer->getScaledContentSize().width / 4) - (this->_combo->getScaledContentWidth() / 2) - 10.f,
        (3.f * (this->m_mainLayer->getScaledContentSize().height / 4.f)) - (this->_combo->getScaledContentHeight()) - 10.f
    });

    this->m_mainLayer->addChild(this->_combo, 5);

    // LoadingCircle
    this->_loadingCircle = LoadingCircleSprite::create(1.f);
    this->m_mainLayer->addChild(this->_loadingCircle, 10);
    this->_loadingCircle->setPosition(CCPoint{
        2.8f*(this->m_mainLayer->getScaledContentSize().width / 4),
        (this->m_mainLayer->getScaledContentSize().height / 2) - 20.f
    });

    this->_loadingCircle->setID(NodeIDS::Modal::LoadingCircle);

    this->_loadingCircle->setScale(0.5f);
    this->_loadingCircle->setOpacity(128);

    this->_loadingCircle->setVisible(false);

    // ID & Search
    this->_searchInput = TextInput::create(200, "Search...");
    this->_searchInput->setID(NodeIDS::Modal::Search);

    this->_searchInput->setCallback(
        [this](const std::string& ret) -> void {
            static auto last_search_time = std::chrono::steady_clock::now();
            auto now = std::chrono::steady_clock::now();
            
            this->_loadingCircle->setVisible(true);
            if(std::chrono::duration_cast<std::chrono::milliseconds>(now - last_search_time).count() < 500) {
                if(this->_scheduledUpdateDisplay) return;
                
                this->scheduleOnce(schedule_selector(LevelLinkModal::UpdateSearch), 0.5f);
                this->_scheduledUpdateDisplay = true;
                
                return;
            }

            last_search_time = now;
            
            this->UpdateDisplay();
        }
    );

    this->_searchInput->setMaxCharCount(20);

    this->m_mainLayer->addChild(this->_searchInput);
    this->_searchInput->setPosition(CCPoint{
        2.8f * (this->m_mainLayer->getScaledContentSize().width / 4),
        3.f*(this->m_mainLayer->getScaledContentSize().height / 4) - 10.f
    });
    
    this->_selectedLevel = nullptr;
    this->_selectedCell = CustomLevelCell::create(nullptr, this, true);
    this->m_mainLayer->addChild(this->_selectedCell);
    this->_selectedCell->setID(NodeIDS::Modal::SelectedCell);
    
    this->_selectedCellLabel = CCLabelBMFont::create("Selected:", "bigFont.fnt");
    this->_selectedCellLabel->setScale(0.5f);
    this->_selectedCellLabel->setID(NodeIDS::Modal::SelectedLabel);
    
    this->_selectedCellLabel->setPosition(CCPoint{
        this->m_mainLayer->getScaledContentSize().width / 4 - 10.f,
        (this->m_mainLayer->getScaledContentSize().height / 2) - 20.f
    });
    
    this->m_mainLayer->addChild(this->_selectedCellLabel, 2);
    
    this->SetupLevelScroll();
    
    this->_selectedCell->setPosition(CCPoint{
        (this->m_mainLayer->getScaledContentSize().width / 4) - (this->_selectedCell->getScaledContentSize().width / 2) - 10.f,
        this->_scrollLayer->getPositionY() - (this->_scrollLayer->getScaledContentSize().height / 2)
    });
}

void LevelLinkModal::SetupLevelScroll() {        
    this->_scrollLayer = ScrollLayer::create(
        { 200, 100 }
    );

    this->_scrollLayer->setID(NodeIDS::Modal::List);

    this->_scrollLayer->setPosition(CCPoint {
        2.8f*(this->m_mainLayer->getScaledContentSize().width / 4),
        (this->m_mainLayer->getScaledContentSize().height / 2) - 20
    });

    // Credit: https://github.com/Fleeym/jukebox/blob/main/jukebox/jukebox/ui/list/nong_list.cpp
    this->_scrollLayer->m_contentLayer->setLayout(geode::SimpleColumnLayout::create()
                                        ->setMainAxisDirection(AxisDirection::TopToBottom)
                                        ->setMainAxisAlignment(MainAxisAlignment::Start)
                                        ->setMainAxisScaling(AxisScaling::Grow)
                                        ->ignoreInvisibleChildren(false));

    this->m_mainLayer->addChild(_scrollLayer, 5);

    this->OnEditorSelect(); // Default to editor
}

void LevelLinkModal::OnSelectPressed(GJGameLevel* level) {
    this->SetSelectedLevel(level);
}

// Button callbacks
void LevelLinkModal::OnLinkBtnPressed(CCObject* obj) {
    if(!this->_selectedLevel) {
        FLAlertLayer::create(
            "Warning", 
            "No <cy>level</c> selected! Please select a level to link.", 
            "Ok"
        )->show();
        return;
    }

    if(!this->_currentLevel) {
        FLAlertLayer::create(
            "Error",
            "Current level <cr>isn't</c> found! This isn't <cy>your</c> fault!",
            "Ok"
        )->show();
        return;
    }

    GJGameLevel* currentLevel = this->_currentLevel;

    LevelType currentLevelType = LevelType::Online;
    if(currentLevel->m_levelType == GJLevelType::Editor) currentLevelType = LevelType::Editor;

    int currentLevelID = ll::Utils::GetLevelID(currentLevel);
    int selectedLevelID = ll::Utils::GetLevelID(this->_selectedLevel);
    
    // I don't get what this does
    const std::vector<LevelLinkData>& allEntries = LinkingManager::Get().GetAllLinks();
    const auto& data = std::find_if(
        allEntries.begin(), 
        allEntries.end(), 
        [&](const LevelLinkData& a) -> bool {
            for(const auto& level : a.Levels) {
                if(level.ID == currentLevelID || level.ID == selectedLevelID) {
                    return true;
                }
            }
            return false;
        }
    );

    if(data != allEntries.end()) {
        FLAlertLayer::create(
            "Error",
            "Levels were already linked together!",
            "Ok"
        )->show();
    }

    LevelLinkData finalData{
        .LinkID = static_cast<int>(LinkingManager::Get().GetHighestLinkID() + 1),
        .Levels = {
            LevelData{
                .ID = currentLevelID,
                .type = currentLevelType  
            },
            LevelData{
                .ID = selectedLevelID,
                .type = this->_type
            }
        }
    };

    LinkingManager::Get().CreateLink(finalData);
    
    LinkingManager::Get().SetCurrentData(finalData);
    this->_parentUI->UpdateVisibility(true);

    FLAlertLayer::create(
        this,
        "Success", 
        "Created link <cg>successfully</c>!", 
        "Ok",
        NULL
    )->show();
}

void LevelLinkModal::OnEditorSelect() {
    if(_type != LevelType::Editor) {
        this->UpdateEditorScroll();
    }
    
    _type = LevelType::Editor;
}

void LevelLinkModal::OnOnlineSelect() {
    if(_type != LevelType::Online) {
        this->UpdateOnlineScroll();
    }
    
    _type = LevelType::Online;
}

// Idk
void LevelLinkModal::loadLevelsFinished(cocos2d::CCArray* levels, char const* key) {
    if(this->_type != LevelType::Online) return;
    
    std::vector<GJGameLevel*> vlevels;
    for(auto* level : CCArrayExt(levels)) {
        GJGameLevel* l = static_cast<GJGameLevel*>(level);
        vlevels.push_back(l);
    }
    
    this->_loadingCircle->setVisible(false);
    this->PopulateScroll(vlevels);
}

void LevelLinkModal::loadLevelsFailed(char const* error)  {
    if(this->_type != LevelType::Online) return;
    
    geode::log::debug("Failed to fetch levels for query: {}", error);
}

/* State updates */
void LevelLinkModal::UpdateSearch(float dt) {
    if(this->_scheduledUpdateDisplay) {
        this->UpdateDisplay();
    }
}

void LevelLinkModal::UpdatePage(Page page) {
    if(page == this->_page) return;

    this->_page = page;

    this->_layerSize = this->GetSizeForPage(page);

    ContentSizeAction* action = ContentSizeAction::create(1.f, this->_layerSize);
    // 0.6f period to match FLAlert easing
    CCEaseElasticOut* elasticatedAct = CCEaseElasticOut::create(action, 0.6f);

    this->m_mainLayer->runAction(elasticatedAct);
    this->_background->runAction(elasticatedAct);
}

void LevelLinkModal::SwapPage() {
    
}

void LevelLinkModal::UpdateDisplay() {
    if(this->_page == Page::Link) {
        this->_scheduledUpdateDisplay = false;

        if(this->_type == LevelType::Editor) this->UpdateEditorScroll();
        else if(this->_type == LevelType::Online) this->UpdateOnlineScroll();
    }
}

void LevelLinkModal::UpdateOnlineScroll() {
    this->ClearScrollLayer();
    
    const std::string& text = this->_searchInput->getString();

    GJSearchObject* searchObj = GJSearchObject::create(SearchType::Search, text.c_str());
    GameLevelManager* glm = GameLevelManager::sharedState();

    glm->m_levelManagerDelegate = this;
    glm->getOnlineLevels(searchObj);
}

void LevelLinkModal::UpdateEditorScroll() {
    // If I get time to refactor this, I will, but for now it works
    this->ClearScrollLayer();
    
    CCArray* levels = LocalLevelManager::get()->m_localLevels;
    std::vector<GJGameLevel*> vlevels;
    for(auto* level : CCArrayExt(levels)) {
        GJGameLevel* l = static_cast<GJGameLevel*>(level);
        if(!l) continue;
        
        vlevels.push_back(l);
    }
    
    std::string text = this->_searchInput->getString();
    if(text.length() <= 0) {
        this->PopulateScroll(vlevels);
        return;
    }

    std::vector<GJGameLevel*> sorted_levels = ll::Utils::SearchLevels(vlevels, text);     
    this->_loadingCircle->setVisible(false);
    this->PopulateScroll(sorted_levels);
}

void LevelLinkModal::UpdateSelectedLevel() {
    this->_selectedCell->UpdateDisplay(this->_selectedLevel);
}

// Scroll modifications
void LevelLinkModal::PopulateScroll(const std::vector<GJGameLevel*>& levels) {
    if(levels.empty()) return;

    this->ClearScrollLayer();

    for(auto* obj : levels) {
        CustomLevelCell* cl = CustomLevelCell::create(obj, this);
        _scrollLayer->m_contentLayer->addChild(cl);
    }

    this->_scrollLayer->m_contentLayer->updateLayout();
    geode::cocos::handleTouchPriority(this);

    this->MoveScrollToTop();
}

void LevelLinkModal::ClearScrollLayer() {
    if(this->_scrollLayer->m_contentLayer->getChildrenCount() > 0) {
        this->_scrollLayer->m_contentLayer->removeAllChildrenWithCleanup(true);
    }
}

void LevelLinkModal::MoveScrollToTop() {
    _scrollLayer->m_contentLayer->setPositionY(
        -_scrollLayer->m_contentLayer->getScaledContentHeight() + 
        _scrollLayer->getScaledContentHeight()
    );
}

/* Close handling */
void LevelLinkModal::FLAlert_Clicked(FLAlertLayer* layer, bool btn_2) { 
    this->onClose(NULL);
}

void LevelLinkModal::SetSelectedLevel(GJGameLevel *level) {
    this->_selectedLevel = level;
    this->UpdateSelectedLevel();
}

void LevelLinkModal::keyDown(enumKeyCodes code, double p1) {
    // If we are typing, don't allow switching.
    if(this->_page == Page::Undefined || this->_searchInput->isFocused()) {
        return BrownModalBase::keyDown(code, p1);
    }

    if(code == enumKeyCodes::KEY_Left && this->_page != Page::Open) {
        this->UpdatePage(Page::Open);
    } else if(code == enumKeyCodes::KEY_Right && this->_page != Page::Link) {
        this->UpdatePage(Page::Link);
    }

    return BrownModalBase::keyDown(code, p1);
}

void LevelLinkModal::keyUp(enumKeyCodes code, double p1) {
    return BrownModalBase::keyUp(code, p1);
}

LevelLinkModal* LevelLinkModal::create(GJGameLevel* current_level, LinkUIImpl* ui, Page landing) {
    auto* modal = new LevelLinkModal(current_level, ui);
    if(modal && modal->init("Add Link", modal->GetSizeForPage(landing))) {
        modal->autorelease();
        return modal;
    }

    return NULL;
}

}