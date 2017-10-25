#pragma once
#include <map>


enum class ArrakisFileTypes
{
	TXT,
	TEXT,
	CNT,
	DICOM,
	PNG,
	GIF
};

namespace ArrakisFileTypeMap
{
	
	inline const ArrakisFileTypes MapStringToArrakisType(const std::string& aString)
	{
		if (!aString.compare("txt"))
			return ArrakisFileTypes::TXT;
		
		if (!aString.compare("text"))
			return ArrakisFileTypes::TEXT;

		if (!aString.compare("cnt"))
			return ArrakisFileTypes::CNT;

		if (!aString.compare("dicom"))
			return ArrakisFileTypes::DICOM;

		if (!aString.compare("png"))
			return ArrakisFileTypes::PNG;

		if (!aString.compare("gif"))
			return ArrakisFileTypes::GIF;
	}
	
}