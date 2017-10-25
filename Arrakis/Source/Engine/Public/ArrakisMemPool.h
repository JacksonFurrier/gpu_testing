#pragma once


enum class MemType
{
	RAM,
	GRAM,
	STORAGE
};

class ArrakisMemPool
{
public:
    ArrakisMemPool();

   /* template<typename T>
    static T GetResourceSlot(const void* aDataPtr, const uint64_t aSize)
    {
        
    }*/

    void GetResourceSlot(const void* aDataPtr);

private:

protected:

};