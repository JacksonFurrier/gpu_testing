#include "RHI/Public/ArrakisShaderTransformed.h"
#include <vector>

class ArrakisFrameGraphAssembler
{
public:
    ArrakisFrameGraphAssembler() = default;

    void AddRenderPass(std::vector<ArrakisShaderTransformed*> aShaders); 
    void AssembleFrameGraph();
    
private:

};