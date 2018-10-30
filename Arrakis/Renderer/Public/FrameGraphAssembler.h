#include <vector>
#include "RHI/Public/ShaderTransformed.h"

class FrameGraphAssembler
{
  public:
    FrameGraphAssembler() = default;

    void AddRenderPass(std::vector<ShaderTransformed*> aShaders);
    void AssembleFrameGraph();

  private:
};