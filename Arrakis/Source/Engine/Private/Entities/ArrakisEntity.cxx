#include "ArrakisEntity.h"
#include "ArrakisComponent.h"

const std::vector<ArrakisComponent*> ArrakisEntity::GetRegisteredComponents() const //make me movable or more effective
{
    std::vector<ArrakisComponent*> vRegisteredComponents;
    for(const auto& vComponent : mComponents)
    {
        if(vComponent->IsRegistered())
        {
            vRegisteredComponents.push_back(vComponent);
        }
    }

    return vRegisteredComponents;
}
