#include "ArrakisRenderingSimulation.h"

ArrakisRenderingSimulation::ArrakisRenderingSimulation(const uint32_t aObjectCount)
{
    mObjects.reserve(aObjectCount);
    for (unsigned int vIndex = 0; vIndex < aObjectCount; vIndex++) {
        auto vType = ArrakisRenderingPrimitive::PRIMITIVE::PYRAMID;
        mObjects.emplace_back(Object{
            vType,
            glm::vec3(0.5 + 0.5 * static_cast<float>(vIndex) / aObjectCount),
            glm::vec3(0.1, 0.5, 0.1),
            0
        });
    }
}

void ArrakisRenderingSimulation::Update(const uint32_t aThreadIndex)
{
    //glm::mat4 vIdentity;
    //glm::mat4 vRotate = glm::rotate(vIdentity, 0.5f, glm::vec3(0.0f, 0.0f, 1.0f));

    //float vRandX = (static_cast<float>(rand() * aThreadIndex) / (RAND_MAX));
    //float vRandY = (static_cast<float>(rand() * aThreadIndex) / (RAND_MAX));
    //float vRandZ = (static_cast<float>(rand() * aThreadIndex) / (RAND_MAX));

    //glm::vec3 vRandomPos = glm::vec3(vRandX, vRandY, vRandZ);
    //mObjects[aThreadIndex].mModel = glm::translate(glm::mat4(1.0f), vRandomPos) * vRotate;    
}
