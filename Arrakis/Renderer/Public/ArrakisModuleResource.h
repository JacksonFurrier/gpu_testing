#pragma once

#include <set>
#include <vector>

#include "Core/Public/SharedPtr.h"

/*class ArrakisResource {
    virtual const void *get() const = 0;
public:
    bool operator==(const ArrakisResource &rhs) const { return get() == rhs.get(); }
    bool operator<(const ArrakisResource &rhs) const { return get() < rhs.get(); }
};*/

//template <typename ResourceType>
class ArrakisModuleResource
{
    const void* mPtr;
    const void* get() const { return mPtr; }

  public:
    ArrakisModuleResource(const void* aPtr) : mPtr(aPtr) {}

    bool operator==(const ArrakisModuleResource& rhs) const { return get() == rhs.get(); }
    bool operator<(const ArrakisModuleResource& rhs) const { return get() < rhs.get(); }
};

class ArrakisShaderTransformed;

class ArrakisModuleResources
{
  public:
    std::set<ArrakisModuleResource> mInputs;
    std::set<ArrakisModuleResource> mOutputs;
    std::set<ArrakisModuleResource> mInouts;
    ArrakisModuleResources() = default;
    ArrakisModuleResources(const std::vector<SharedPtr<ArrakisShaderTransformed>>& aShaders);
    ArrakisModuleResources(const std::set<ArrakisModuleResource>& aInputs,
                           const std::set<ArrakisModuleResource>& aOutputs,
                           const std::set<ArrakisModuleResource>& aInouts)
      : mInputs(aInputs), mOutputs(aOutputs), mInouts(aInouts) {}
};