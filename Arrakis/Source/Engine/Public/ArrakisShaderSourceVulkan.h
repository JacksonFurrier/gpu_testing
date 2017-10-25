#pragma once

#include <memory>

#include "ArrakisShaderSourceImpl.h"

struct ArrakisShaderSourceVulkan{
    typedef std::shared_ptr<ArrakisShaderSourceVulkan> tPtr;
    typedef std::shared_ptr<const ArrakisShaderSourceVulkan> tConstPtr;

    ArrakisShaderSourceVulkan(ArrakisShaderSourceImpl aImpl) : mImpl(aImpl)
    {
    }

    ArrakisShaderSourceImpl mImpl;
};