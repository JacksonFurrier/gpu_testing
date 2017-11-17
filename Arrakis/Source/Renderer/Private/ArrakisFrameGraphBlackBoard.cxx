#include "ArrakisFrameGraphBlackBoard.h"
#include "RHI/Public/ArrakisFrameGraphResource.h"
#include "RHI/Public/ArrakisFrameGraphMutableResource.h"

#include <unordered_map>
#include <typeindex>

ArrakisFrameGraphBlackBoard::ArrakisFrameGraphBlackBoard()
{
        
}


//TODO: 
std::unordered_map<std::type_index,
    std::shared_ptr<ArrakisFrameGraphBlackBoardTMP::ArrakisFrameGraphData>> ArrakisFrameGraphBlackBoard::mPassData;