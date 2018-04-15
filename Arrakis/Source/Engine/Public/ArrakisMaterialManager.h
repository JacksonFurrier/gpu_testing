#pragma once

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include "glm/glm.hpp"
#include <glm/gtc/matrix_transform.hpp>

#include <map>
#include <vector>
#include <iostream>

struct ArrakisMaterial {
    glm::vec4 albedo;       // or scattering for participating maida
    glm::vec4 specular;     // or absorption coefficient
    ArrakisMaterial() {}
    ArrakisMaterial(bool solid, float roughness, glm::vec3 albedo, glm::vec3 specular) : albedo(albedo, solid), specular(specular, roughness) {}
};

class ArrakisMaterialManager {
    std::map<std::string, uint32_t> mMaterialIndices;
    std::vector<ArrakisMaterial> mMaterials;
public:

    ArrakisMaterialManager() {AddMaterial("default", ArrakisMaterial(false,0,glm::vec3(0),glm::vec3(0)));}
    uint32_t AddMaterial(const std::string &aName, const ArrakisMaterial &aMaterial);       //returns the index of the stored material
    const ArrakisMaterial* GetMaterials() const {return mMaterials.data();}
    const uint32_t GetIndex(const std::string &aName) const {return mMaterialIndices.find(aName)->second;}
    uint32_t size() const {return mMaterials.size();}

    const ArrakisMaterial& operator[](uint32_t i) const {return mMaterials[i];}
    ArrakisMaterial& operator[](uint32_t i) {return mMaterials[i];}
};