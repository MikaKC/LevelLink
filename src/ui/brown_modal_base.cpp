#include "brown_modal_base.h"

namespace ll {
    
bool BrownModalBase::init(const std::string& title, CCSize layer_size) {
    this->_layerSize = layer_size;

    // We'll see if touch prios are fixed.....
    // CCTouchDispatcher::get()->registerForcePrio(this, 2, );

    if (!this->initWithColor({ 0, 0, 0, 105 })) return false;

    auto winSize = CCDirector::get()->getWinSize();

    this->m_mainLayer = CCLayer::create();
    this->addChild(this->m_mainLayer);

    this->m_background = NineSlice::create("GJ_square01.png", { 0, 0, 80, 80 });
    this->m_background->setContentSize(layer_size);
    this->m_background->setPosition(winSize.width / 2, winSize.height / 2);
    this->m_mainLayer->addChild(m_background);

    this->m_buttonMenu = CCMenu::create();
    this->m_buttonMenu->setZOrder(100);
    this->m_mainLayer->addChild(this->m_buttonMenu);

    this->m_mainLayer->ignoreAnchorPointForPosition(false);
    this->m_mainLayer->setPosition(winSize / 2);
    this->m_mainLayer->setContentSize(layer_size);
    this->m_mainLayer->setLayout(
        CopySizeLayout::create()
            ->add(this->m_buttonMenu)
            ->add(m_background)
    );

    this->m_title = CCLabelBMFont::create("", "bigFont.fnt");
    this->m_title->setZOrder(2);
    this->m_mainLayer->addChildAtPosition(
        this->m_title, 
        Anchor::Top, 
        CCPoint { 0, -20.f }
    );

    if(title.length() > 0) {
        this->m_title->setString(title.c_str());
        this->m_title->limitLabelWidth(
            this->_layerSize.width - 50.f, 
            0.7f, 
            .1f
        );

        CCSprite* floor_line = CCSprite::createWithSpriteFrameName("floorLine_001.png");
        this->m_mainLayer->addChildAtPosition(
            floor_line, 
            Anchor::Top, 
            CCPoint { 
                0,
                -20.f - (this->m_title->getScaledContentHeight() / 2) - 5.f
            }
        );

        floor_line->setScaleX(0.7f);

        if(floor_line->getScaledContentWidth() >= this->_layerSize.width) {
            // Hardcoded cuz I'm lazy
            floor_line->setScaleX(0.4f); 
        }

        // Dim the line
        floor_line->setOpacity(120);
    }


    this->SetupModal();
    
    this->m_close_btn = CCMenuItemExt::createSpriteExtraWithFrameName(
        "GJ_closeBtn_001.png", 
        1.0f, 
        [this](auto btn) {
            this->onClose(btn);
        }
    );

    this->m_buttonMenu->addChildAtPosition(
        this->m_close_btn, 
        geode::Anchor::TopLeft, 
        CCPoint { 
            10.f, 
            -10.f 
        }
    );
    
    this->setKeypadEnabled(true);
    this->setTouchEnabled(true);
    
    // Again, are touches fixed (hopefully)
    // geode::cocos::handleTouchPriority(this);

    return true;
}

void BrownModalBase::keyBackClicked() {
    this->onClose(nullptr);
}

void BrownModalBase::keyDown(enumKeyCodes key, double p1) {
    if (key == KEY_Space) return;
    return FLAlertLayer::keyDown(key, p1);
}

void BrownModalBase::onClose(CCObject*) {
    this->setKeypadEnabled(false);
    this->setTouchEnabled(false);
    this->removeFromParent();
}

}