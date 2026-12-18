#include "combo_box.h"
#include "content_size_action.h"

namespace ll {

bool ComboBox::init() {
    if(!cocos2d::CCLayer::init()) return false;

    this->_touched = false;
    this->_isOpen = false;
    this->_callback = nullptr;
    this->_labels = {};

    this->_comboBG = geode::NineSlice::create("square02b_001.png", { 0, 0, 80, 80 });
    this->_comboBG->setOpacity(100u);
    this->_comboBG->setAnchorPoint({ 0.5f, 1.0f });
    this->_comboBG->setContentSize(CCSize {
        200.f, 60.f
    });
    this->_comboBG->setScale(0.5f);
    this->_comboBG->setColor(_ccColor3B { 0, 0, 0 });
    
    this->setContentSize(this->_comboBG->getScaledContentSize());
    
    this->_comboTitle = cocos2d::CCLabelBMFont::create("None", "bigFont.fnt");
    this->_comboTitle->setAnchorPoint({ 0.f, 0.5f });

    const float maximum_width = this->getScaledContentWidth() / 2.f;
    this->_comboTitle->setScale(maximum_width / this->_comboTitle->getContentWidth());
    
    this->_comboBG->setPosition({ this->getScaledContentWidth() / 2, this->getScaledContentHeight() });
    this->_comboTitle->setPosition(CCPoint {
        10.f,
        this->getScaledContentHeight() / 2.f    
    });

    this->addChild(this->_comboTitle, 1);
    this->addChild(this->_comboBG, 0);

    this->_comboArrow = CCSprite::createWithSpriteFrameName("edit_downBtn_001.png");
    this->_comboArrow->setPosition(CCPoint {
        this->getScaledContentWidth() - 20.f,
        this->getScaledContentHeight() / 2.f
    });
    this->_comboArrow->setScale(0.5f);
    this->addChild(this->_comboArrow, 1);
    
    this->_comboMenu = CCMenu::create();
    this->_comboMenu->setPosition(CCPoint { 0, -(this->getScaledContentHeight() / 4) });
    this->_comboMenu->setContentSize(this->getScaledContentSize());
    
    this->addChild(this->_comboMenu);

    this->setTouchEnabled(true);

    return true;
}

void ComboBox::SetComboCallback(ComboCallback cb) {
    this->_callback = cb;
}

void ComboBox::OnChildClick(cocos2d::CCObject* sender) {
    if(!this->_isOpen) return; 
    
    CCMenuItemSpriteExtra* label = static_cast<CCMenuItemSpriteExtra*>(sender);
    cocos2d::CCLabelBMFont* label_spr = static_cast<cocos2d::CCLabelBMFont*>(label->getNormalImage());
    
    if(!label_spr)  {
        geode::log::error("Combo box item is not a label!");
        return;
    }

    this->SetComboTitle(label_spr->getString());
    if(this->_callback) this->_callback(sender->getTag());

    this->OnBodyClick();
}

float ComboBox::GetCombinedLabelHeights() {
    float height = 0;
    for(const auto& pair : this->_labels) {
        height += pair.second.label->getScaledContentHeight();
        height += pair.second.label->getScaledContentHeight() * 0.5f; 
    }
    return height;
}

void ComboBox::OnBodyClick() {
    if(this->_labels.size() == 0) return;
    if(this->_comboBG->numberOfRunningActions() > 0) this->_comboBG->stopAllActions();

    float combos_height = 0;
    if(!this->_isOpen) combos_height = this->GetCombinedLabelHeights();
    float desired_height = (this->getScaledContentHeight() + combos_height) * 2;

    cocos2d::CCSize size = { (this->getScaledContentWidth()*2) * (this->_isOpen ? 1.f : 1.1f), desired_height };
    ContentSizeAction* action = ContentSizeAction::create(1.f, size);
    cocos2d::CCEaseElasticOut* content_size = cocos2d::CCEaseElasticOut::create(action, 0.6);

    if(this->_comboBG) this->_comboBG->runAction(content_size);

    if(!this->_isOpen) {
        for(auto& pair : this->_labels) {
            pair.second.label->runAction(CCFadeTo::create(0.3f, 255));
            pair.second.label->setEnabled(true);
        }
        this->_comboArrow->runAction(CCEaseInOut::create(cocos2d::CCRotateTo::create(0.3f, 180.f), 2.0f));
    } else {
        for(auto& pair : this->_labels) {
            pair.second.label->runAction(CCFadeTo::create(0.3f, 0));
            pair.second.label->setEnabled(false);
        }
        this->_comboArrow->runAction(CCEaseInOut::create(cocos2d::CCRotateTo::create(0.3f, 0), 2.0f));
    }

    this->_isOpen = !this->_isOpen;
}

void ComboBox::SetComboTitle(const char* title) {
    this->_comboTitle->setCString(title);

    const float maximum_width = this->getScaledContentWidth() / 2.f;
    this->_comboTitle->setScale(maximum_width / this->_comboTitle->getContentWidth());
}

void ComboBox::CreateOption(const char* title, uint8_t id) {
    cocos2d::CCLabelBMFont* label_spr = cocos2d::CCLabelBMFont::create(title, "bigFont.fnt");
    const float maximum_width = this->getScaledContentWidth() / 2.f;
    label_spr->setScale(maximum_width / label_spr->getContentWidth());

    CCMenuItemSpriteExtra* label = CCMenuItemSpriteExtra::create(label_spr, this, menu_selector(ComboBox::OnChildClick));
    this->_labels.insert(std::pair(id, ComboLabel { title, label }));
    
    label->setTag(id);
    label->setOpacity(0);
    label->setEnabled(false);
    
    float y_pos = 0;
    if(this->_labels.size() > 1) {
        CCMenuItemSpriteExtra* last_label = this->_labels[this->_labels.size() - 2].label;
        y_pos = (last_label->getPositionY() - (last_label->getScaledContentHeight() / 2)) - label->getScaledContentHeight() * 1.1f;
    }

    label->setPosition(CCPoint {
        this->getScaledContentWidth() / 2,
        y_pos
    });

    this->_comboMenu->addChild(label);
}

bool ComboBox::ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent*) {
    cocos2d::CCPoint touch_location = touch->getLocation();
    touch_location = this->getParent()->convertToNodeSpace(touch_location);

    if(this->boundingBox().containsPoint(touch_location)) {
        _touched = true;
        return true;
    }

    return false;
}

void ComboBox::ccTouchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent*) { }

void ComboBox::ccTouchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent*) {
    if(_touched) {
        _touched = false;

        cocos2d::CCPoint touch_location = touch->getLocation();
        touch_location = this->getParent()->convertToNodeSpace(touch_location);

        if(this->boundingBox().containsPoint(touch_location)) this->OnBodyClick();
    }
}

void ComboBox::AddOption(std::string_view title, uint8_t id) {
    this->CreateOption(title.data(), id);
    
    if(!this->_labels.empty() && this->_labels.size() <= 1) {
        this->SetComboTitle(title.data());
    }
}

void ComboBox::SetState(uint8_t selected_id) {
    if(_labels.empty()) return;

    auto val = this->_labels.find(selected_id);
    if(val == this->_labels.end()) return;

    this->SetComboTitle((*val).second.title.c_str());
}

void ComboBox::onExit() {
    this->setTouchEnabled(false);
    cocos2d::CCLayer::onExit();
}

/* Idk why this fixes touches ngl */
void ComboBox::registerWithTouchDispatcher() {
    cocos2d::CCTouchDispatcher* dispatcher = CCDirector::sharedDirector()->getTouchDispatcher();
    dispatcher->addTargetedDelegate(this, cocos2d::kCCMenuHandlerPriority - 1, true);
}

ComboBox* ComboBox::create() {
    ComboBox* node = new ComboBox;
    if(node && node->init()) node->autorelease();
    else return NULL;

    return node;
}

}