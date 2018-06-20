#pragma once
#include "ArrakisCamera.h"

#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/quaternion.hpp>

#define _USE_MATH_DEFINES
#include <math.h>

#ifdef _WIN32
#include "Windows.h"
#else 
//yo do smt
#endif

namespace ArrakisInput{    
    enum Key {
        // virtual keys
        KEY_SHUTDOWN,
        // physical keys
        KEY_UNKNOWN,
        KEY_ESC,
        KEY_UP,
        KEY_DOWN,
        KEY_LEFT,
        KEY_RIGHT,
        KEY_SPACE,
        KEY_P,
        KEY_L,
        KEY_D,
        KEY_PLUS,
        KEY_MINUS
    };

    enum class Mouse
    {
        MOUSE_MOVE,
        MOUSE_WHEEL
    };
};//should separate them later


class ArrakisInputHandler{
public:
    ArrakisInputHandler();
    static void MoveCamera(ArrakisCamera& aCamera, ArrakisInput::Key aKey);
    static void MoveCamera(ArrakisCamera& aCamera, ArrakisInput::Mouse aMouse, int32_t aPosX, int32_t aPosY, glm::vec2& aMousePos);    
    static void MoveCamera(ArrakisCamera& aCamera, ArrakisInput::Mouse aMouse, const short aWheelDelta);    

    static void RotateCamera(glm::vec3& aViewVec, const glm::vec3& aViewOrigin, double aAngle, double aAxisX, double aAxisY, double aAxisZ);
private:
    //he will have smt, the white rabbit knows it
    //- (\(\
    //(= ':')
    //(..(")(")
};

inline void ArrakisInputHandler::MoveCamera(ArrakisCamera& aCamera, ArrakisInput::Key aKey)
{
    switch (aKey) {
    case ArrakisInput::Key::KEY_SHUTDOWN:
    case ArrakisInput::Key::KEY_ESC:
#ifdef _WIN32
        PostQuitMessage(0); //do smt yo bitch, have specific quitmessages for Arrakis....
#else 
        //yo do smt
#endif      
        break;
    case ArrakisInput::Key::KEY_UP:
        aCamera.mEyePos -= glm::vec3(0.05f);
        break;
    case ArrakisInput::Key::KEY_DOWN:
        aCamera.mEyePos += glm::vec3(0.05f);
        break;
    case ArrakisInput::Key::KEY_LEFT:
        aCamera.mEyePos -= glm::vec3(0.5f, 0.0f, 0.0f);
        break;
    case ArrakisInput::Key::KEY_RIGHT:
        aCamera.mEyePos += glm::vec3(0.5f, 0.0f, 0.0f);
        break;
    case ArrakisInput::Key::KEY_SPACE:
        //aCamera = true;
        aCamera.mOptions.x = !aCamera.mOptions.x;
        break;
    case ArrakisInput::Key::KEY_P:
        //aCamera = true;
        aCamera.mOptions.y = !aCamera.mOptions.y;
        break;
    case ArrakisInput::Key::KEY_L:
        //aCamera = true;
        aCamera.mOptions.z = !aCamera.mOptions.z;
        break;
    case ArrakisInput::Key::KEY_D:
        //aCamera = true;
        aCamera.mOptions.w = !aCamera.mOptions.w;
        break;

    case ArrakisInput::Key::KEY_PLUS:
        //aCamera = true;
        aCamera.mTransfer.options.x *= 1.2;
        break;

    case ArrakisInput::Key::KEY_MINUS:
        //aCamera = true;
        aCamera.mTransfer.options.x /= 1.2;
        break;
    default:
        break;
    }
}

inline void ArrakisInputHandler::MoveCamera(ArrakisCamera& aCamera, ArrakisInput::Mouse aMouse, int32_t aPosX, int32_t aPosY, glm::vec2& aMousePos)
{
    const float vShiftX = (aMousePos.x - static_cast<float>(aPosX)) * aCamera.mRotateSpeed;
    const float vShiftY = (aMousePos.y - static_cast<float>(aPosY)) * aCamera.mRotateSpeed;

    glm::vec3 vAxis = glm::cross(aCamera.mCenter - aCamera.mEyePos, aCamera.mUp);
    vAxis = glm::normalize(vAxis);

    glm::vec3 vSide(-(aCamera.mEyePos.z-aCamera.mCenter.z), 0, (aCamera.mEyePos.x-aCamera.mCenter.x));
    if (glm::length(vSide) == 0) vSide = glm::vec3(1, 0, 0);
    else vSide = glm::normalize(vSide);

    RotateCamera(aCamera.mEyePos, aCamera.mCenter, -vShiftY, vSide.x, vSide.y, vSide.z);
    RotateCamera(aCamera.mEyePos, aCamera.mCenter, vShiftX, 0.0f, 1.0f, 0.0f);
}

inline void ArrakisInputHandler::MoveCamera(ArrakisCamera& aCamera, ArrakisInput::Mouse aMouse, const short aWheelDelta)
{
    glm::vec3 vDiff(aCamera.mEyePos - aCamera.mCenter);
    float vZoom = static_cast<float>(aWheelDelta) / 100.0f * aCamera.mZoomSpeed;
    float vLen = glm::length(vDiff);
    vLen -= vZoom * pow(static_cast<float>(vLen+1), 1.0f/2.0f);
    const float vLimit = 0.5f; //Harcoded limit for now
    if (vLen < vLimit) vLen = vLimit;
    aCamera.mEyePos = aCamera.mCenter + glm::normalize(vDiff) * vLen;
}

inline void ArrakisInputHandler::RotateCamera(glm::vec3& aViewVec, const glm::vec3& aViewOrigin, double aAngle, double aAxisX, double aAxisY, double aAxisZ)
{

    glm::quat vQuat;
    vQuat.x = aAxisX * sin(aAngle / 2.0f);
    vQuat.y = aAxisY * sin(aAngle / 2.0f);
    vQuat.z = aAxisZ * sin(aAngle / 2.0f);
    vQuat.w = cos(aAngle / 2.0f);

    aViewVec = aViewOrigin + (vQuat * (aViewVec-aViewOrigin));
}
