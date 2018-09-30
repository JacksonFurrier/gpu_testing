#pragma once

#include <mutex>
#include <queue>
#include <variant>

#include "Renderer/Public/ArrakisShaderTypes.h"  //for AML types

// The shell pushes the window events to the renderer
class SharedEventQueue
{
  public:
    enum Feature
    {
        TOGGLE_TRANSMITTANCE,
        TOGGLE_ROTATE,
        TOGGLE_TESTDATA,
        TOGGLE_QUALITY,
        TOGGLE_SEGMENTATION
    };
    struct ButtonStates
    {
        uint32_t mLeftMouseButton = 0;
        uint32_t mRightMouseButton = 0;
        uint32_t mMiddleMouseButton = 0;
        uint32_t mButton_1 = 0;
        uint32_t mButton_2 = 0;
        uint32_t mButton_3 = 0;
        uint32_t mButton_lctrl = 0;
        uint32_t mButton_lshift = 0;
        uint32_t mButton_uparrow = 0;
        uint32_t mButton_downarrow = 0;
        uint32_t mButton_rightarrow = 0;
        uint32_t mButton_leftarrow = 0;
    };
    struct MouseMovement
    {
        AML::vec2 mVector;
    };
    struct MouseWheel
    {
        float mValue;
    };
    struct WindowEvent
    {
        std::variant<Feature, MouseMovement, MouseWheel> mEvent;
        ButtonStates mButtonStates;
    };

    void PushEvent(const WindowEvent& aEvent) {
        std::lock_guard<std::mutex> vLock(mMutex);
        mEvents.push(aEvent);
    }

    bool PopEvent(WindowEvent& aEvent) {
        std::lock_guard<std::mutex> vLock(mMutex);
        if (mEvents.size() == 0)
            return false;
        aEvent = mEvents.front();
        mEvents.pop();
        return true;
    }

    /*WindowEvent PopEvent() {
        std::lock_guard<std::mutex> vLock(mMutex);
        auto ret = mEvents.front();
        mEvents.pop();
    }

    bool HasEvenet() const {
        std::lock_guard<std::mutex> vLock(mMutex);
        return mEvents.size() > 0;
    }*/

  private:
    mutable std::mutex mMutex;
    std::queue<WindowEvent> mEvents;
};