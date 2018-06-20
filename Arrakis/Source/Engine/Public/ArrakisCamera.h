#pragma once 

#include "ArrakisShaderParamBlock.h"

#include <memory>
#include <glm/glm.hpp>

//should do an abstract singleton later in the universe

struct ArrakisCamera{
    typedef std::shared_ptr<ArrakisCamera> tPtr;
    typedef std::shared_ptr<const ArrakisCamera> tConstPtr;

    static ArrakisCamera& GetInstance()
    {
        static ArrakisCamera vInstance;
        return vInstance;
    }

    ArrakisCamera(ArrakisCamera const&) = delete; //dont implement
    void operator=(ArrakisCamera const&) = delete; //dont implement

    glm::vec3 mEyePos;
    glm::vec3 mCenter;
    glm::vec3 mUp;

    glm::mat4 mViewProjection;
    glm::vec3 mRotate;
    glm::ivec4 mOptions;
    shaderparams::TransferSettings mTransfer;



    float mZoom, mZoomSpeed, mRotateSpeed;

    

private:
    ArrakisCamera()
    : mEyePos(0.5, 0.5, -2), mCenter(0.5f, 0.5f, 0.5f), mUp(0.0f, 1.0f, 0.0f),
        mZoom(0.0f), mZoomSpeed(0.3f), mRotateSpeed(0.02f), mViewProjection(),
        mRotate(0.0f), mOptions(0), mTransfer() //beware
    {        
    }

};