#include "ArrakisFrameGraph.h"

#include "RHI/Public/ArrakisShaderTransformed.h" //TODO later on use this way so decouple generated shdaers and transformed ones
#include "ArrakisImGuiRenderModule.h"

#include <vector>


void Foo()
{
    ArrakisFrameGraph vFrameGraph;

    std::vector<ArrakisShaderTransformed*> vCubeShaders;

    ArrakisShaderStage vVertexStage = ArrakisShaderStage::VERTEX;
    ArrakisShaderStage vFragmentStage = ArrakisShaderStage::FRAGMENT;

    //vCubeShaders = { new CubeVert(vVertexStage), new CubeFrag(vFragmentStage) }; //Renderpass / Subpass

    //Test it with simple cube rendering

}
