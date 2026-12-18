#ifndef CONTENT_SIZE_ACTION_H
#define CONTENT_SIZE_ACTION_H

#include <Geode/Geode.hpp>
using namespace geode::prelude;

namespace ll {

// Action to change the content size of a node over time
class ContentSizeAction : public cocos2d::CCActionInterval {
public:
    bool initWithDuration(float duration, const cocos2d::CCSize& s);
    
    virtual void startWithTarget(cocos2d::CCNode *pTarget);
    virtual void update(float time);

    static ContentSizeAction* create(float duration, const cocos2d::CCSize& s);

private:
    float _startContentWidth{};
    float _startContentHeight{};

    float _endContentWidth{};
    float _endContentHeight{};

    float _deltaContentWidth{};
    float _deltaContentHeight{};
};

}

#endif