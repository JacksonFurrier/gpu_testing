#include "ArrakisCExpansionEntity.h"
#include "ArrakisComponent.h"
#include "ArrakisEntityTable.h"

ArrakisCExpansionEntity::ArrakisCExpansionEntity() 
{
	//register all components
	//message passing
	//trigger event!	
    mComponents = std::vector<ArrakisComponent*>();
    mID = 0;
}

ArrakisCExpansionEntity::ArrakisCExpansionEntity(const uint64_t aID)
{	
    mComponents = std::vector<ArrakisComponent*>();
    mID = aID;    
}

ArrakisComponent* ArrakisCExpansionEntity::AddComponent()
{
	return nullptr;
}

void ArrakisCExpansionEntity::AddComponent(ArrakisComponent* aComponent)
{	
	mComponents.push_back(aComponent);
}

void ArrakisCExpansionEntity::RegisterAllComponents() const
{
    for (const auto& vComponent : mComponents)
        vComponent->Register();
}

void ArrakisCExpansionEntity::Compute() const
{
	
}

void ArrakisCExpansionEntity::Delete() const
{
	
}

ArrakisCExpansionEntity::~ArrakisCExpansionEntity()
{
	
}