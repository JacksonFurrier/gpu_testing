#include <exception>
#include <assert.h>

#include "ArrakisMaterialManager.h"

uint32_t ArrakisMaterialManager::AddMaterial(const std::string &aName, const ArrakisMaterial &aMaterial)
{
    assert(mMaterialIndices.find(aName) == mMaterialIndices.end());
    uint32_t vIndex = mMaterials.size();
    mMaterials.push_back(aMaterial);
    mMaterialIndices[aName] = vIndex;
    return vIndex;
}