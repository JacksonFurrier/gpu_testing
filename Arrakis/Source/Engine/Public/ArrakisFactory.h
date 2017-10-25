#pragma once
#include <string>

class ArrakisEntity;
class ArrakisFactory
{
public:
	ArrakisFactory() = delete;

	ArrakisFactory(const ArrakisFactory& aFactory) = delete;
	ArrakisFactory& operator=(ArrakisFactory aFactory) = delete;

	static void BakeEntities(std::string aFileName);

private:

	static void CookEntitiesWithComponents(std::string aFilename);
};
