#include "ArrakisCNSPolynomialComponent.h"

ArrakisCNSPolynomialComponent::ArrakisCNSPolynomialComponent()
{

}

ArrakisCNSPolynomialComponent::ArrakisCNSPolynomialComponent(uint64_t aUID) : mID(aUID)
{
 //register me
}

void ArrakisCNSPolynomialComponent::Register()
{
    mRegistered = true;

    if(mComputeState)
    {
        
    }

    if(mRenderState)
    {
        
    }

}

void ArrakisCNSPolynomialComponent::Update()
{

}
