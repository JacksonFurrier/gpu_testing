#pragma once

#include <vector>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "ArrakisRenderingPrimitive.h"
#include "ArrakisBackbuffer.h"


class ArrakisRenderingSimulation{
public:
    ArrakisRenderingSimulation(const uint32_t aObjectCount);

    void SetFrameDataSize(uint64_t aSize)
    {
        uint32_t vOffset = 0;
        for (auto &vObject : mObjects) {
            vObject.mFrameDataOffset = vOffset;
            vOffset += aSize;
        }
    }

    void Update(const uint32_t aThreadIndex);

    struct Object {
        ArrakisRenderingPrimitive::PRIMITIVE mPrimitive;
        glm::vec3 mLightPos;
        glm::vec3 mLightColor;

        uint32_t mFrameDataOffset;

        glm::mat4 mModel;
    };

    const std::vector<Object>& GetObjects() const
    {
        return mObjects;
    }

    const uint32_t GetNumObjects() const
    {
        return mObjects.size();
    }

private:
    std::vector<Object> mObjects;
};
