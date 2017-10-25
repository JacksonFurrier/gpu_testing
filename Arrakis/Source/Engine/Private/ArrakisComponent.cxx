#include "ArrakisComponent.h"
#include "ArrakisDataTable.h"

//struct ArrakisPendingRegistrantInfo
//{
//	const std::string mName;
//	const std::string mPackageName;
//
//	ArrakisPendingRegistrantInfo(const std::string aName, const std::string aPackageName)
//		: mName(aName)
//		, mPackageName(aPackageName)
//	{
//	}
//
//	static std::map<ArrakisComponent*, ArrakisPendingRegistrantInfo>& GetMap()
//	{
//		static std::map<ArrakisComponent*, ArrakisPendingRegistrantInfo> PendingRegistrantInfo;
//		return PendingRegistrantInfo;
//	}
//};
//
//struct ArrakisPendingRegistrant
//{
//	ArrakisComponent*	mObject;
//	ArrakisPendingRegistrant*	mNextAutoRegisters;
//
//	ArrakisPendingRegistrant(ArrakisComponent* InObject)
//		: mObject(InObject)
//		, mNextAutoRegisters(nullptr)
//	{
//	}
//};
//
//
//static ArrakisPendingRegistrant* gFirstArrakisRegistrant = nullptr;
//static ArrakisPendingRegistrant* gLastArrakisRegistrants = nullptr;
//
//ArrakisComponent::ArrakisComponent()
//{
//
//}
//
//void ArrakisComponent::Register(const std::string aPackageName, const std::string aName)
//{
//	ArrakisPendingRegistrant* PendingRegistration = new ArrakisPendingRegistrant(this);
//	ArrakisPendingRegistrantInfo::GetMap().emplace(this, ArrakisPendingRegistrantInfo(aName, aPackageName));
//
//	if (gLastArrakisRegistrants)
//	{
//		gLastArrakisRegistrants->mNextAutoRegisters = PendingRegistration;
//	}
//	else
//	{
//		//check(!GFirstPendingRegistrant); TODO
//		gFirstArrakisRegistrant = PendingRegistration;
//	}
//
//	gLastArrakisRegistrants = PendingRegistration;	
//}

bool ArrakisComponent::IsRegistered() const
{
    return mRegistered;
}

void ArrakisComponent::AddData(void* aDataPtr, uint64_t aSize)
{
    mDataPtrs.push_back(aDataPtr);
    mDataSizes.push_back(aSize);
}

void ArrakisComponent::AddData(uint32_t aIndex)
{
    mDataPtrs.push_back(ArrakisDataTable::GetData(aIndex));
    mDataSizes.push_back(ArrakisDataTable::GetDataSize(aIndex));
}

const std::vector<void*>& ArrakisComponent::GetDataPtrs()
{
    return mDataPtrs;
}

const std::vector<uint64_t>& ArrakisComponent::GetDataSizes()
{
    return mDataSizes;
}
