#pragma once

#include <vulkan/vulkan.h>
#include <vector>
#include "glm/glm.hpp"

class ArrakisLightManager {
public:

    class PointLight {
    public:
        PointLight() : mPos(0), mColor(0) {}
        PointLight(const glm::vec3 &aPos, const glm::vec3 &aColor) : mPos(aPos), mColor(aColor) {}
    
        glm::vec3 mPos;
        glm::vec3 mColor;
    };

    ArrakisLightManager() : mLights() {}
    ArrakisLightManager(const std::vector<PointLight> &aLights) : mLights(aLights) {}

    void AddLight(const PointLight &aLight);
    void LoadTestSceneLighting();
    void Write(uint8_t *aPtr) const;
    VkDeviceSize GetBufferSize() const;

    uint32_t Size() const {return mLights.size();}
    PointLight& Get(uint32_t aIndex) {return mLights[aIndex];}
    const PointLight& Get(uint32_t aIndex) const {return mLights[aIndex];}

    PointLight& operator[](uint32_t aIndex) {return mLights[aIndex];}
    const PointLight& operator[](uint32_t aIndex) const {return mLights[aIndex];}

private:

    std::vector<PointLight> mLights;
};