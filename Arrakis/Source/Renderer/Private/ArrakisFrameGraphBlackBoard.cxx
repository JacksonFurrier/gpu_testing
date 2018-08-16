#include "ArrakisFrameGraphBlackBoard.h"
#include "RHI/Public/ArrakisFrameGraphMutableResource.h"
#include "RHI/Public/ArrakisFrameGraphResource.h"

#include <typeindex>
#include <unordered_map>

ArrakisFrameGraphBlackBoard::ArrakisFrameGraphBlackBoard() {
}

//TODO:
std::unordered_map<std::type_index,
                   std::shared_ptr<ArrakisFrameGraphBlackBoardTMP::ArrakisFrameGraphData>>
  ArrakisFrameGraphBlackBoard::mPassData;