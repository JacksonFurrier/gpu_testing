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
    mLights[0] = PointLight(glm::vec3(0.5f, 1.f, 0.5f), 0.7f * glm::vec3(1.f));
}

void ArrakisLightManager::Write(uint8_t *aPtr) const
{
    glm::uvec4 *vLightConfig = reinterpret_cast<glm::uvec4 *>(aPtr);
    *vLightConfig = glm::uvec4(mLights.size(), 0, 0, 0);
    glm::vec4 *vData = reinterpret_cast<glm::vec4 *>(aPtr + sizeof(glm::uvec4) / sizeof(uint8_t));
    for (uint32_t i = 0; i < mLights.size(); ++i) {
        vData[0] = glm::vec4(mLights[i].mPos, 1);
        vData[1] = glm::vec4(mLights[i].mColor, 1);
        vData += 2;
    }
}

size_t ArrakisLightManager::GetBufferSize() const
{
    return sizeof(glm::uvec4) + mLights.size() * 2 * sizeof(glm::vec4);
}

void ArrakisLightManager::LoadLights(const std::vector<PointLight> &aLights)
{
    mLights = aLights;
}