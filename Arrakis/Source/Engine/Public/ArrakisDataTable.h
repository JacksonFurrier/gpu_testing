#pragma once
#include <string>


class ArrakisDataTable
{
public:
    ArrakisDataTable();

    static uint64_t ReadFile(const std::string& aFileName);
    static void AddData(const std::string& aFileName);

    friend class ArrakisComponent;
    friend class ArrakisComputeObjectVulkan;
protected:

    static uint64_t* GetData();
    static uint64_t* GetData(const uint64_t& aLineIdx);
    static uint64_t GetDataSize(const uint64_t& aLineIdx);

};
