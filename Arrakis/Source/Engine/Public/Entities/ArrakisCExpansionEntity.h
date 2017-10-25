#pragma once
#include "ArrakisEntity.h"
#include <vector>

class ArrakisComponent;
class ArrakisCExpansionEntity : public ArrakisEntity
{
public:
	ArrakisCExpansionEntity();
	ArrakisCExpansionEntity(const uint64_t aID);

	ArrakisComponent* AddComponent(); /*Some parameters that I dont know now */
	void AddComponent(ArrakisComponent* aComponent);
    void RegisterAllComponents() const final override;

	void Compute() const;
	void Delete() const;

	~ArrakisCExpansionEntity() final override;

private:
	
};