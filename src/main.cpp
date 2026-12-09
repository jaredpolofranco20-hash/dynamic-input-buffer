#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/CCTouchDispatcher.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <chrono>
#include <string>

using namespace geode::prelude;
using Clock = std::chrono::steady_clock;

namespace {
    enum class ScreenSide {
        Left,
        Right
    };

    struct SideTouchState {
        bool hasBufferedTouch = false;
        Clock::time_point lastTouchDownTime{};
        bool fingerDown = false;
    };

    struct DualTouchManager {
        SideTouchState left;
        SideTouchState right;
        CCLabelBMFont* indicatorLabel = nullptr;
    };

    DualTouchManager& getTouchManager() {
        static DualTouchManager mgr;
        return mgr;
    }

    ScreenSide getSideFromTouch(CCTouch* touch) {
        float winWidth = CCDirector::get()->getWinSize().width;
        float touchX = touch->getLocation().x;
        return (touchX < winWidth * 0.5f) ? ScreenSide::Left : ScreenSide::Right;
    }

    void recordTouchDown(CCTouch* touch, Clock::time_point now) {
        auto& mgr = getTouchManager();
        if (getSideFromTouch(touch) == ScreenSide::Left) {
            mgr.left.fingerDown = true;
            mgr.left.lastTouchDownTime = now;
            mgr.left.hasBufferedTouch = true;
        } else {
            mgr.right.fingerDown = true;
            mgr.right.lastTouchDownTime = now;
            mgr.right.hasBufferedTouch = true;
        }
    }

    void recordTouchUp(CCTouch* touch) {
        auto& mgr = getTouchManager();
        if (getSideFromTouch(touch) == ScreenSide::Left) {
            mgr.left.fingerDown = false;
        } else {
            mgr.right.fingerDown = false;
        }
    }

    void triggerBufferIndicator(const char* tagText) {
        if (!Mod::get() || !Mod::get()->getSettingValue<bool>("show-indicator")) {
            return;
        }

        auto* label = getTouchManager().indicatorLabel;
        if (!label || !label->getParent()) {
            return;
        }

        label->setString(tagText);
        label->stopAllActions();
        label->setOpacity(175);

        auto* hold = CCDelayTime::create(0.12f);
        auto* fade = CCFadeOut::create(0.25f);
        auto* seq = CCSequence::create(hold, fade, nullptr);
        label->runAction(seq);
    }
}
