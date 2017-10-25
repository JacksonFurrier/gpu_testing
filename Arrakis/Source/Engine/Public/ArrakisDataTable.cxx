#include "ArrakisDataTable.h"

#include <fstream>
#include <iterator>
#include <iostream>
#include <vector>
#include <map>

struct DataCellDesc
{    
    uint64_t mSize;
    uint64_t mDataOffset;
};

std::map<uint64_t, DataCellDesc> gDataRegistry;
std::vector<uint32_t> gData;

//std::ifstream vInFile(aFileName);
//
//vInFile.seekg(0, std::ios_base::end);
//std::size_t size = vInFile.tellg();
//vInFile.seekg(0, std::ios_base::beg);
//
//std::cout << size << std::endl;
//
//gData.resize(gData.size() + size / sizeof(uint32_t));
//
//
//vInFile.read(reinterpret_cast<char*>(&gData[0]), size);
//
//vInFile.close();
//uint32_t vLineCount = std::count(std::istream_iterator<char>(vInFile),
//    std::istream_iterator<char>(),
//    '\n');



ArrakisDataTable::ArrakisDataTable()
{

}

uint64_t ArrakisDataTable::ReadFile(const std::string& aFileName) /* OPTIMIZE ME */
{
    std::ifstream vInFile(aFileName);

    std::cout << aFileName << std::endl;
    

    vInFile.unsetf(std::ios_base::skipws);

    std::istream_iterator<char> vFileStream(vInFile);
    std::istream_iterator<char> vEof;

    uint64_t vElement = 0;
    uint64_t vSize = 0;
    uint64_t vLineCount = 0;
    while (vFileStream != vEof)
    {
        gData.push_back(*vFileStream);
        
        ++vSize;
        ++vElement;

        if (*vFileStream == '\n')
        {
            gDataRegistry.emplace(vLineCount, DataCellDesc{vSize, vElement - vSize});
            vSize = 0;
            ++vLineCount;
        }
        ++vFileStream;
    }

    std::cout << vElement << std::endl;
    std::cout << vLineCount << std::endl;

    return vLineCount;
}

void ArrakisDataTable::AddData(const std::string& aFileName)
{


}

uint64_t* ArrakisDataTable::GetData(const uint64_t& aLineIdx)
{
    std::map<uint64_t, DataCellDesc>::iterator vRegistryIt;
    vRegistryIt = gDataRegistry.find(aLineIdx);

    return reinterpret_cast<uint64_t*>(&gData[vRegistryIt->second.mDataOffset]); //this is hacky
}

uint64_t ArrakisDataTable::GetDataSize(const uint64_t& aLineIdx)
{
    std::map<uint64_t, DataCellDesc>::iterator vRegistryIt;
    vRegistryIt = gDataRegistry.find(aLineIdx);
    
    return vRegistryIt->second.mSize;
}

uint64_t* ArrakisDataTable::GetData()
{
    return nullptr;
}



