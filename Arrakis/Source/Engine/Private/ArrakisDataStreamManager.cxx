#include "ArrakisDataStreamManager.h"
#include <memory>

struct ArrakisStreamRequest
{
	ArrakisStreamRequest() : mStreamReferenced(0) //hack it should be zero
	{
		
	}

    void AddRequest() /* think after it */
	{
        ++mStreamReferenced;
	}

	int32_t mStreamReferenced;
	ArrakisStreamDelegate mDelegate;
	bool mLoadFailed;
};

std::vector< std::shared_ptr<ArrakisStreamRequest> > gStreamRequests;

ArrakisDataStreamManager::ArrakisDataStreamManager()
{

}

void ArrakisDataStreamManager::RequestAsyncLoad(const std::vector<std::string*> aAssetSource, ArrakisStreamDelegate aDelegate) //later on add priority
{
	
}

void ArrakisDataStreamManager::RequestAsyncLoad(const std::string& aAssetSource, std::function<void()>&& aCallback)
{
	RequestAsyncLoad(aAssetSource, nullptr); //not yet implemented
}

void ArrakisDataStreamManager::RequestAsyncLoad(ArrakisStreamDelegate&& aDelegate)
{
	std::shared_ptr<ArrakisStreamRequest> vNewRequest = std::make_shared<ArrakisStreamRequest>();
	vNewRequest->mDelegate = aDelegate;   

	gStreamRequests.reserve(gStreamRequests.size() + 1);

	//macro me
	for (const auto& vRequest : gStreamRequests)
	{
		if (vRequest == vNewRequest)
		{
			//log event
            vRequest->AddRequest();
		}

	}

    vNewRequest->AddRequest();
	gStreamRequests.push_back(vNewRequest);

	for (const auto& vRequest : gStreamRequests)
	{
		CheckCompletedRequests(vRequest.get());
	}
}

void ArrakisDataStreamManager::CheckCompletedRequests(ArrakisStreamRequest* aStreamable)
{
	for(const auto& vRequest : gStreamRequests )
	{
		vRequest->mStreamReferenced--;
		if(vRequest->mStreamReferenced == 0)
		{
			//call delegate
			vRequest->mDelegate.Invoke();
		}
	}
}

void ArrakisDataStreamManager::SynchronousLoad(const std::vector<std::string*> aAssetSource, ArrakisStreamDelegate aDelegate)
{
}

void ArrakisDataStreamManager::SynchronousLoad(const std::string& aAssetSource, ArrakisStreamDelegate aDelegate)
{
}

bool ArrakisDataStreamManager::HasAsyncCompleted(const std::vector<std::string*> aAssetSource) const
{
	return false;
}

bool ArrakisDataStreamManager::HasAsyncCompleted(const std::string& aAssetSource) const
{
	return false;
}

ArrakisDataStreamManager::~ArrakisDataStreamManager()
{
}

