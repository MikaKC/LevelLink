#pragma once

#include <Geode/Geode.hpp>
using namespace geode::prelude;

#include "combo_box.h"

#include "../core/types.h"

#include "../utils/utils.h"

#include "../hooks/level_info_layer_hook.h"
#include "../hooks/edit_level_layer_hook.h"

#include "brown_modal_base.h" 

#include "custom_level_cell.h"

namespace ll {

class LevelLinkModal final : public ll::BrownModalBase, 
                       public FLAlertLayerProtocol, 
                       public LevelManagerDelegate, 
                       public CustomLevelCellDelegate {
public:
    enum class Page {
        Undefined = -1,
        Open = 0,
        Link = 1
    };

    static constexpr CCSize OpenModalSize{ 250, 160 };
    static constexpr CCSize LinkModalSize{ 400, 250 };

public:
    LevelLinkModal(GJGameLevel* current_level, LinkUIImpl* layer_ui, Page landing = Page::Link);
    ~LevelLinkModal();
    
    void SetSelectedLevel(GJGameLevel* level);
    void UpdateSearch(float dt);

    void SetupModal() override;
    
    static LevelLinkModal* create(GJGameLevel* current_level, LinkUIImpl* layer_ui, Page landing = Page::Link);

private:
    void SetupModalUI();
    void SetupLevelScroll();

    void OnLinkBtnPressed(CCObject* obj);
    
    void OnEditorSelect();
    void OnOnlineSelect();
    
    void loadLevelsFinished(cocos2d::CCArray* levels, char const* key) override;
    void loadLevelsFailed(char const* error) override;
    
    void UpdatePage(Page page);
    void SwapPage();

    void UpdateDisplay();

    void UpdateOnlineScroll();
    void UpdateEditorScroll();

    void UpdateSelectedLevel();

    void PopulateScroll(const std::vector<GJGameLevel*>& levels);
    void ClearScrollLayer();
    void MoveScrollToTop();

    void FLAlert_Clicked(FLAlertLayer* layer, bool btn_2) override;

    // CustomLevelCellDelegate (should make that more clear)
    void OnSelectPressed(GJGameLevel* level) override;

    void keyDown(enumKeyCodes code, double) override;
    void keyUp(enumKeyCodes code, double) override;

private:
    inline constexpr CCSize GetSizeForPage(Page page) {
        if(page == Page::Link) return OpenModalSize;
        else return LinkModalSize;
    }

private:
    Page _page{ Page::Undefined };

    // Link Page
    CCLabelBMFont* _typeLabel{};
    ScrollLayer* _scrollLayer{}; 
    TextInput* _searchInput{};
    LoadingCircleSprite* _loadingCircle{};
    CCLabelBMFont* _selectedCellLabel{};
    CustomLevelCell* _selectedCell{};
    ComboBox* _combo{};

    bool _scheduledUpdateDisplay{ false };
    LevelType _type{ LevelType::Undefined };

    LinkUIImpl* _parentUI{};

    GJGameLevel* _currentLevel{};
    GJGameLevel* _selectedLevel{};
};

}