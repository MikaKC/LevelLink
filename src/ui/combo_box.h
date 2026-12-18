#ifndef COMBO_BOX_H
#define COMBO_BOX_H

#include <Geode/Geode.hpp>
using namespace geode::prelude;

namespace ll {

using ComboCallback = std::function<void(uint16_t)>;

struct ComboLabel {
    std::string title;
    CCMenuItemSpriteExtra* label;
};

// Combo box with click to drop down
// Add to any node
class ComboBox : public cocos2d::CCLayer {
public:
    bool init();
    void SetComboCallback(ComboCallback cb);
    void AddOption(std::string_view, uint8_t);

    void SetState(uint8_t selected_id);

    void onExit() override;

    static ComboBox* create();

private:
    void OnChildClick(cocos2d::CCObject*);
    void OnBodyClick();

    void SetComboTitle(const char*);

    void CreateOption(const char*, uint8_t);

    bool ccTouchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*) override;
    void ccTouchMoved(cocos2d::CCTouch*, cocos2d::CCEvent*) override;
    void ccTouchEnded(cocos2d::CCTouch*, cocos2d::CCEvent*) override;
    
    void registerWithTouchDispatcher() override;

    float GetCombinedLabelHeights();

private:
    geode::NineSlice* _comboBG{};

    cocos2d::CCLabelBMFont* _comboTitle{};
    cocos2d::CCMenu* _comboMenu{};
    cocos2d::CCSprite* _comboArrow{};
    
    bool _isOpen{ false };
    bool _touched{ false };

    ComboCallback _callback{};
    std::unordered_map<uint8_t, ComboLabel> _labels{};
};

}

#endif