#pragma once
#include <stdint.h>
#include <vector>

//make me super thread safe, and handle deletion of memory  
class ArrakisEntity;
class ArrakisEntityTable
{
public:
	ArrakisEntityTable();

    static void RegisterEntity(ArrakisEntity* aEntity);
    static void RegisterEntity(uint64_t aID, ArrakisEntity* aEntity);

private:
    friend class ArrakisFactory;
    friend class ArrakisComputeObjectVulkan;

    static const std::vector<ArrakisEntity*> GetEntities();
};