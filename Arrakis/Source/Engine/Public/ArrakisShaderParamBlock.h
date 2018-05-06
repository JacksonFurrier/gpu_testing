#pragma once
#include <cstdint>

namespace shaderparams{

//TODO do not rely on compiler to use std140 layout
//TODO move lower frequency data to another descriptor set
struct ArrakisShaderParamBlock {
    float mLightPos[4];
    float mLightColor[4];
    float mModel[4 * 4];
    float mViewProjection[4 * 4];
    float mCameraPos[4];
    int32_t mOptions[4];
};

} // namespace