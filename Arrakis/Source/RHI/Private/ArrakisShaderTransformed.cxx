#include "ArrakisShaderTransformed.h"

ArrakisShaderTransformed::ArrakisShaderTransformed(ArrakisShaderStage& aShaderStage)
    : mStage(aShaderStage)
{         
}

ArrakisShaderStage ArrakisShaderTransformed::GetStage() const
{
    return mStage;
}

ArrakisShaderTransformed::tConstPCrossShader ArrakisShaderTransformed::GetShader() const
{
    return mShader;
}
