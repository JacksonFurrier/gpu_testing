#pragma once


class ArrakisMemPool
{
public:
	ArrakisMemPool();	

	friend class ArrakisAsyncUploadVulkan;

private:

	//approach 1.
	template<typename T>
	static T GetResourceSlot(const void* aDataPtr)
	{
		return nullptr;
	}

	static bool AllocateMemory(const void* aDataPtr);

	template<typename  T>
	static void AddResourceSlot(const void* aDataPtr)
	{

	}

	//approach 2.
	class MemoryRegistry;

	

};
