#pragma once
#include <vector>

class ArrakisComponent
{
public: 
	ArrakisComponent(){};

	virtual void Update(){}

    bool IsRegistered() const;
    virtual void Register() {}

    void AddData(void* aDataPtr, uint64_t aSize);
    void AddData(uint32_t aIndex);

    const std::vector<void*>& GetDataPtrs();
    const std::vector<uint64_t>& GetDataSizes();
   
	virtual ~ArrakisComponent(){}

protected:
	//add tick function and message passing interface
    std::vector<void*> mDataPtrs;
    std::vector<uint64_t> mDataSizes;

    std::vector<ArrakisComponent*> mChildComponents;

    bool mRegistered  = false;
    uint32_t mRenderState : 1;
    uint32_t mComputeState : 1;

private:
	//no idea
};
