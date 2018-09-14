#pragma once

#include <iostream>
#include <map>
#include <vector>

#include "ArrakisShaderTypes.h"

typedef uint16_t ArrakisMaterialHandle;

struct ArrakisMaterial
{
    AML::vec4 albedo;    // or scattering for participating maida
    AML::vec4 specular;  // or absorption coefficient
    ArrakisMaterial() {}
    ArrakisMaterial(bool solid, float roughness, AML::vec3 albedo, AML::vec3 specular)
      : albedo(albedo.x, albedo.y, albedo.z, solid),
        specular(specular.x, specular.y, specular.z, roughness) {}
};

class ArrakisMaterialManager
{
    std::map<std::string, ArrakisMaterialHandle> mMaterialIndices;
    std::vector<ArrakisMaterial> mMaterials;

  public:
    static const ArrakisMaterialHandle EmptyMaterial = 0;

    ArrakisMaterialManager() {
        AddMaterial("default", ArrakisMaterial(false, 0, AML::vec3(0), AML::vec3(0)));
    }
    ArrakisMaterialHandle AddMaterial(
      const std::string& aName,
      const ArrakisMaterial& aMaterial);  //returns the index of the stored material
    const ArrakisMaterial* GetMaterials() const { return mMaterials.data(); }
    const ArrakisMaterialHandle GetIndex(const std::string& aName) const {
        return mMaterialIndices.find(aName)->second;
    }
    uint32_t size() const { return mMaterials.size(); }

    const ArrakisMaterial& operator[](ArrakisMaterialHandle i) const { return mMaterials[i]; }
    ArrakisMaterial& operator[](ArrakisMaterialHandle i) { return mMaterials[i]; }
};