#include "Renderer/Public/ArrakisShaderTypes.h"

namespace TestFragResources
{
struct TransferSettings
{
    enum TransferOptions : uint32_t
    {
        SEGMENT_BIT = 1
    };
    AML::vec4 roptions;
    AML::vec4 goptions;
    AML::vec4 boptions;
    AML::vec4 minvalues;  //position.xzy; density
    AML::vec4 maxvalues;  //position.xzy; density
    AML::ivec4 options;
};

struct param_block
{
    AML::vec4 campos;
    AML::ivec4 options;
    TransferSettings transfer;
    AML::vec4 raysettings;  //x: step distance, (y,z): steplimit
};

struct PointLight
{
    AML::vec4 pos;
    AML::vec4 color;
};

}  // namespace TestFragResources
