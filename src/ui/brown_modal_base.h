#ifndef BROWN_MODAL_BASE_H
#define BROWN_MODAL_BASE_H

#include <Geode/Geode.hpp>
using namespace geode::prelude;

namespace ll {

// TODO: replace with geode::Popup<>
class BrownModalBase : public FLAlertLayer {
public:
    bool init(const std::string& title, CCSize layer_size);

    void keyBackClicked();
    void keyDown(enumKeyCodes key, double p1);

    void onClose(CCObject*);

    virtual void SetupModal() = 0;

protected:
    NineSlice* m_background;
    CCMenuItemSpriteExtra* m_close_btn;
    CCLabelBMFont* m_title;

    CCSize _layerSize;
};

}

#endif