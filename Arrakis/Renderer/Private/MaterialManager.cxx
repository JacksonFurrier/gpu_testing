#include "Renderer/Public/MaterialManager.h"

#include <assert.h>
#include <exception>

MaterialHandle MaterialManager::AddMaterial(const std::string& aName,
                                                          const Material& aMaterial) {
    assert(mMaterialIndices.find(aName) == mMaterialIndices.end());
    MaterialHandle vIndex = mMaterials.size();
    mMaterials.push_back(aMaterial);
    mMaterialIndices[aName] = vIndex;
    return vIndex;
}