#include "ArrakisFactory.h"
#include "ArrakisFileTypes.h"
#include "ArrakisEntity.h"
#include "ArrakisEntityTable.h"
#include "ArrakisCExpansionEntity.h"
#include "ArrakisCNSPolynomialComponent.h"
#include "ArrakisDataTable.h"

#include <fstream>



// TODO: Created memory mapped I/O

void ArrakisFactory::BakeEntities(std::string aFileName)
{
	ArrakisEntity* vEntity = nullptr;

	char const* vFilterPatterns[6] = { "txt", "text", "cnt", "DICOM", "png", "gif" };
	
	std::string vType;
	for(const std::string& vFileType : vFilterPatterns)
	{
		if( !vFileType.compare(aFileName.substr(aFileName.size() - vFileType.size(), vFileType.size())) )
		{
			vType = vFileType;
		}
	}

	//if (vType.empty())
	//	return nullptr; //too silent

		ArrakisFileTypes vEType = ArrakisFileTypeMap::MapStringToArrakisType(vType);	

	switch(vEType)
	{
		case ArrakisFileTypes::TXT:
		{	
			CookEntitiesWithComponents(aFileName);
			break;
	    }
		case ArrakisFileTypes::TEXT:
			break;

		case ArrakisFileTypes::DICOM:
			break;

		case ArrakisFileTypes::CNT:				
			break;

		case ArrakisFileTypes::GIF:
			break;

		case ArrakisFileTypes::PNG:
			break;
	}

	//return vEntity;
}

 void ArrakisFactory::CookEntitiesWithComponents(std::string aFilename)
{	
    uint64_t vLineCount = ArrakisDataTable::ReadFile(aFilename);
            
    ArrakisCExpansionEntity* vEntity = nullptr;
    ArrakisCNSPolynomialComponent* vComponent = nullptr;
    
	for (uint32_t i = 0; i < vLineCount; ++i)
	{
		vEntity = new ArrakisCExpansionEntity(i);

        vComponent = new ArrakisCNSPolynomialComponent();
        vComponent->AddData(i);
        
        vEntity->AddComponent(vComponent);
		ArrakisEntityTable::RegisterEntity(i, vEntity); //create mersenne twister custom unique id generation
	}

    const std::vector<ArrakisEntity*> vEntityTable = ArrakisEntityTable::GetEntities();
    for (const auto& vEntity : vEntityTable)
        vEntity->RegisterAllComponents();

}