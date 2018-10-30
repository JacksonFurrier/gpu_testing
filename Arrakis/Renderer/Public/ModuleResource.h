#pragma once

#include <set>
#include <vector>

#include "Core/Public/SharedPtr.h"

/*class Resource {
    virtual const void *get() const = 0;
public:
    bool operator==(const Resource &rhs) const { return get() == rhs.get(); }
    bool operator<(const Resource &rhs) const { return get() < rhs.get(); }
};*/

//template <typename ResourceType>
class ModuleResource
{
    const void* mPtr;
    const void* get() const { return mPtr; }

  public:
    ModuleResource(const void* aPtr) : mPtr(aPtr) {}

    bool operator==(const ModuleResource& rhs) const { return get() == rhs.get(); }
    bool operator<(const ModuleResource& rhs) const { return get() < rhs.get(); }
};

class ShaderTransformed;

class ModuleResources
{
  public:
    std::set<ModuleResource> mInputs;
    std::set<ModuleResource> mOutputs;
    std::set<ModuleResource> mInouts;
    ModuleResources() = default;
    ModuleResources(const std::vector<SharedPtr<ShaderTransformed>>& aShaders);
    ModuleResources(const std::set<ModuleResource>& aInputs,
                           const std::set<ModuleResource>& aOutputs,
                           const std::set<ModuleResource>& aInouts)
      : mInputs(aInputs), mOutputs(aOutputs), mInouts(aInouts) {}
};