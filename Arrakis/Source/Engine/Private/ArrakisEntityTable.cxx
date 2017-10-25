#include "ArrakisEntityTable.h"
#include "ArrakisEntity.h"

#include <map>
#include <vector>

std::map<uint64_t, uint64_t> gEntitiesRegistry; //later on add more info or shared_ptr, unique_ptr
std::vector<ArrakisEntity*> gEntities;

ArrakisEntityTable::ArrakisEntityTable()
{
	
}

void ArrakisEntityTable::RegisterEntity(ArrakisEntity* aEntity)
{
    
}

void ArrakisEntityTable::RegisterEntity(uint64_t aID, ArrakisEntity* aEntity)
{

	std::map<uint64_t, uint64_t>::iterator vEntityIt;
	vEntityIt = gEntitiesRegistry.find(aID);

	if (vEntityIt != gEntitiesRegistry.end())
		return; //throw error or smt

    gEntities.push_back(aEntity);
    gEntitiesRegistry.emplace(aID, gEntities.size());
}

const std::vector<ArrakisEntity*> ArrakisEntityTable::GetEntities()
{
    return gEntities;
}
