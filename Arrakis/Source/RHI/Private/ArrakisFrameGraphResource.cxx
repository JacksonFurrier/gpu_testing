#include "ArrakisFrameGraphResource.h"

ArrakisFrameGraphResource::ArrakisFrameGraphResource() : mAlignment(0) //later on optimize with union
{

}

ArrakisFrameGraphResource::ArrakisFrameGraphResource(const unsigned& aSize) : mAlignment(aSize) 
{
}
