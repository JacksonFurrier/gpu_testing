#include <vector>
#include "RHI/Public/ArrakisShaderTransformed.h"

class ArrakisFrameGraphAssembler
{
  public:
    ArrakisFrameGraphAssembler() = default;

    void AddRenderPass(std::vector<ArrakisShaderTransformed*> aShaders);
    void AssembleFrameGraph();

  private:
};