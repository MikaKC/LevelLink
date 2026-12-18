#include "content_size_action.h"

namespace ll {

bool ContentSizeAction::initWithDuration(float duration, const cocos2d::CCSize& s) {
    if(!cocos2d::CCActionInterval::initWithDuration(duration)) return false;

    this->_endContentWidth = s.width;
    this->_endContentHeight = s.height;

    return true;
}

void ContentSizeAction::startWithTarget(cocos2d::CCNode *pTarget) {
    cocos2d::CCActionInterval::startWithTarget(pTarget);
    
    this->_startContentWidth = pTarget->getContentSize().width;
    this->_startContentHeight = pTarget->getContentSize().height;

    this->_deltaContentWidth = this->_endContentWidth - this->_startContentWidth;
    this->_deltaContentHeight = this->_endContentHeight - this->_startContentHeight;
}

void ContentSizeAction::update(float time) {
    if(!m_pTarget) return;

    m_pTarget->setContentSize({ this->_startContentWidth + (this->_deltaContentWidth * time), this->_startContentHeight + (this->_deltaContentHeight * time) });
    m_pTarget->m_bTransformDirty = true;
}

ContentSizeAction* ContentSizeAction::create(float duration, const cocos2d::CCSize& s) {
    ContentSizeAction* csa = new ContentSizeAction;
    if(csa && csa->initWithDuration(duration, s)) csa->autorelease();
    else return NULL;

    return csa;
}

}