#pragma once
#include <string>
#include <vector>
#include "ArrakisDelegate.h"

/*
 * enum class DataLoadType { GPU, RAM, STORAGE }
 * enum class SSD : public STORAGE
 * enum class HDD : public STORAGE
 * enum class MSSD : public STORAGE 
 */

DECLARE_DELEGATE( ArrakisStreamDelegate )
DECLATE_DELEGATE_OneParam( ArrakisStreamDelegateOneParam, void* )
DECLATE_DELEGATE_TwoParams(ArrakisStreamDelegateTwoParams, void* , uint64_t)

//generate reflection data
class ArrakisDataStreamManager
{
public:
	ArrakisDataStreamManager();

	void RequestAsyncLoad(const std::vector<std::string*> aAssetSource, ArrakisStreamDelegate aDelegate);
	virtual void RequestAsyncLoad(const std::string& aAssetSource, std::function<void()>&& aCallback); //passing in lambdas

	void RequestAsyncLoad(ArrakisStreamDelegate&& aDelegate);
    
	void SynchronousLoad(const std::vector<std::string*> aAssetSource, ArrakisStreamDelegate aDelegate);
	void SynchronousLoad(const std::string& aAssetSource, ArrakisStreamDelegate aDelegate);

	bool HasAsyncCompleted(const std::vector<std::string*> aAssetSource) const;
	bool HasAsyncCompleted(const std::string& aAssetSource) const;

	virtual ~ArrakisDataStreamManager();

private:
	void CheckCompletedRequests(struct ArrakisStreamRequest* aStreamable);
};
