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

    static void RotateCamera(glm::vec3& aViewVec, double aAngle, double aAxisX, double aAxisY, double aAxisZ);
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
        break;
    default:
        break;
    }
}

inline void ArrakisInputHandler::MoveCamera(ArrakisCamera& aCamera, ArrakisInput::Mouse aMouse, int32_t aPosX, int32_t aPosY, glm::vec2& aMousePos)
{
    const float vShiftX = (aMousePos.x - static_cast<float>(aPosX)) * aCamera.mRotateSpeed;
    const float vShiftY = (aMousePos.y - static_cast<float>(aPosY)) * aCamera.mRotateSpeed;

    //glm::vec3 vAxis = glm::cross(aCamera.mCenter - aCamera.mEyePos, aCamera.mUp);
    //vAxis = glm::normalize(vAxis);

    RotateCamera(aCamera.mEyePos, vShiftY, 0.0f, 1.0f, 0.0f);
    RotateCamera(aCamera.mEyePos, vShiftX, 0.0f, 0.0f, 1.0f);
}

inline void ArrakisInputHandler::MoveCamera(ArrakisCamera& aCamera, ArrakisInput::Mouse aMouse, const short aWheelDelta)
{
    aCamera.mEyePos += glm::vec3(static_cast<float>(aWheelDelta) / 100.0f);    
}

inline void ArrakisInputHandler::RotateCamera(glm::vec3& aViewVec, double aAngle, double aAxisX, double aAxisY, double aAxisZ)
{
    glm::quat vTemp, vQuatView, vResult;

    vTemp.x = aAxisX * sin(aAngle / 2.0f);
    vTemp.y = aAxisY * sin(aAngle / 2.0f);
    vTemp.z = aAxisZ * sin(aAngle / 2.0f);
    vTemp.w = cos(aAngle / 2.0f);

    vQuatView.x = aViewVec.x;
    vQuatView.y = aViewVec.y;
    vQuatView.z = aViewVec.z;
    vQuatView.w = 0;

    vResult = vTemp * vQuatView * glm::conjugate(vTemp);

    aViewVec.x = vResult.x;
    aViewVec.y = vResult.y;
    aViewVec.z = vResult.z;
}
