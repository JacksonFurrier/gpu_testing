#include "ArrakisFrameGraph.h"

#include "RHI/Public/ArrakisShaderTransformed.h" //TODO later on use this way so decouple generated shdaers and transformed ones
#include "CubeVert.h" //using directives need to be unset or deleted from generated shaders
#include "CubeFrag.h"

#include "ImguiVert.h"
#include "ImguiFrag.h"

#include "ArrakisImGuiRenderModule.h"

#include <vector>


void Foo()
{
    ArrakisFrameGraph vFrameGraph;

    std::vector<ArrakisShaderTransformed*> vCubeShaders;

    ArrakisShaderStage vVertexStage = ArrakisShaderStage::VERTEX;
    ArrakisShaderStage vFragmentStage = ArrakisShaderStage::FRAGMENT;

    vCubeShaders = { new CubeVert(vVertexStage), new CubeFrag(vFragmentStage) }; //Renderpass / Subpass

    std::vector<ArrakisShaderTransformed*> vGuiShaders;
    vGuiShaders = { new ImguiVert(vVertexStage), new ImguiFrag{vFragmentStage} }; // Renderpass / Subpass

    ArrakisImGuiRenderModule::AddRenderGuiPass(vFrameGraph, vCubeShaders);
//     //add another module too
}


