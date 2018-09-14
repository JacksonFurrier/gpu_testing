#include "Renderer/Public/ArrakisMaterialManager.h"

#include <assert.h>
#include <exception>

ArrakisMaterialHandle ArrakisMaterialManager::AddMaterial(const std::string& aName,
                                                          const ArrakisMaterial& aMaterial) {
    assert(mMaterialIndices.find(aName) == mMaterialIndices.end());
    ArrakisMaterialHandle vIndex = mMaterials.size();
    mMaterials.push_back(aMaterial);
    mMaterialIndices[aName] = vIndex;
    return vIndex;
}