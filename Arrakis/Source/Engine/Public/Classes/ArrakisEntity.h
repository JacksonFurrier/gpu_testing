#pragma once
#include <vector>

class ArrakisComponent;
class ArrakisEntity
{
public:
	ArrakisEntity(){}

	ArrakisEntity(ArrakisEntity&& aOther){}

	virtual void RegisterAllComponents() const {} //yeah    

    virtual const std::vector<ArrakisComponent*> GetRegisteredComponents() const;
	virtual ~ArrakisEntity(){}

protected:
    uint64_t mID;
    std::vector<ArrakisComponent*> mComponents;

private:

};
