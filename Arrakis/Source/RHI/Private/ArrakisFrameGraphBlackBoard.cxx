#include "ArrakisFrameGraphBlackBoard.h"
#include "ArrakisFrameGraphResource.h"
#include "ArrakisFrameGraphMutableResource.h"

#include <unordered_map>
#include <typeindex>

ArrakisFrameGraphBlackBoard::ArrakisFrameGraphBlackBoard()
{
        
}


//TODO: 
std::unordered_map<std::type_index,
    std::shared_ptr<ArrakisFrameGraphBlackBoardTMP::ArrakisFrameGraphData>> ArrakisFrameGraphBlackBoard::mPassData;