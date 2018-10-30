#pragma once

#include <iostream>
#include <map>
#include <vector>

#include "ShaderTypes.h"

typedef uint16_t MaterialHandle;

struct Material
{
    AML::vec4 albedo;    // or scattering for participating maida
    AML::vec4 specular;  // or absorption coefficient
    Material() {}
    Material(bool solid, float roughness, AML::vec3 albedo, AML::vec3 specular)
      : albedo(albedo.x, albedo.y, albedo.z, solid),
        specular(specular.x, specular.y, specular.z, roughness) {}
};

class MaterialManager
{
    std::map<std::string, MaterialHandle> mMaterialIndices;
    std::vector<Material> mMaterials;

  public:
    static const MaterialHandle EmptyMaterial = 0;

    MaterialManager() {
        AddMaterial("default", Material(false, 0, AML::vec3(0), AML::vec3(0)));
    }
    MaterialHandle AddMaterial(
      const std::string& aName,
      const Material& aMaterial);  //returns the index of the stored material
    const Material* GetMaterials() const { return mMaterials.data(); }
    MaterialHandle GetIndex(const std::string& aName) const {
        return mMaterialIndices.find(aName)->second;
    }
    uint32_t size() const { return mMaterials.size(); }

    const Material& operator[](MaterialHandle i) const { return mMaterials[i]; }
    Material& operator[](MaterialHandle i) { return mMaterials[i]; }
};