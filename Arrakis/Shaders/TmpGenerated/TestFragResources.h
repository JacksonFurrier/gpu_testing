#include "Renderer/Public/ArrakisShaderTypes.h"

namespace TestFragResources
{
struct TransferSettings
{
    AML::vec4 roptions;
    AML::vec4 goptions;
    AML::vec4 boptions;
};

struct param_block
{
    AML::vec4 campos;
    AML::ivec4 options;
    TransferSettings transfer;
};

struct PointLight
{
    AML::vec4 pos;
    AML::vec4 color;
};

}  // namespace TestFragResources
