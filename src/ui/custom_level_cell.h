#ifndef CUSTOM_LEVEL_CELL_H
#define CUSTOM_LEVEL_CELL_H

#include <Geode/Geode.hpp>
using namespace geode::prelude;

namespace ll {

class CustomLevelCellDelegate {
public:
    virtual void OnSelectPressed(GJGameLevel*) = 0;
};

class CustomLevelCell : public cocos2d::CCLayerColor {
public:
    bool init(GJGameLevel* level, CustomLevelCellDelegate* layer, bool no_select_btn);
    void UpdateDisplay(GJGameLevel* level);
    void OnSelectBtnPressed(cocos2d::CCObject* sender);

    static CustomLevelCell* create(GJGameLevel* level, CustomLevelCellDelegate* layer, bool no_select_btn = false);
private:
    GJGameLevel* _level{};
    CustomLevelCellDelegate* _delegate{};
    CCSize _layerSize{ 200, 35 };
    
    /* UI Elements */
    GJDifficultySprite* _difficultySprite{};
    CCLabelBMFont* _nameLabel{};
    CCLabelBMFont* _idLabel{};
    ButtonSprite* _selectSprite{};

    bool _disableSelect{ false };
};

}

#endif