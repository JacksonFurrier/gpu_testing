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
        TOGGLE_ROTATE
    };
    struct ButtonStates
    {
        uint32_t mLeftMouseButton : 1 = 0;
        uint32_t mRightMouseButton : 1 = 0;
        uint32_t mMiddleMouseButton : 1 = 0;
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