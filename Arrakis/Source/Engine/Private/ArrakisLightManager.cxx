#include "ArrakisLightManager.h"

#if defined(NDEBUG) && defined(__GNUC__)
#define U_ASSERT_ONLY __attribute__((unused))
#else
#define U_ASSERT_ONLY
#endif

void ArrakisLightManager::AddLight(const PointLight &aLight)
{
    mLights.push_back(aLight);
}

void ArrakisLightManager::LoadTestSceneLighting()
{
    mLights.resize(1);
    mLights[0] = PointLight(glm::vec3(0.5, 0.5, -0.5), glm::vec3(4));
}

void ArrakisLightManager::Write(uint8_t *aPtr) const
{
    uint32_t *vNumLights = reinterpret_cast<uint32_t *>(aPtr);
    *vNumLights = mLights.size();
    glm::vec3 *vData = reinterpret_cast<glm::vec3 *>(aPtr + sizeof(uint32_t) / sizeof(uint8_t));
    for (uint32_t i = 0; i < mLights.size(); ++i) {
        vData[0] = mLights[i].mPos;
        vData[1] = mLights[i].mColor;
        vData += 2;
    }
}

VkDeviceSize ArrakisLightManager::GetBufferSize() const
{
    return sizeof(uint32_t) + mLights.size() * 2 * sizeof(glm::vec3);
}
