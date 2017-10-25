#pragma once

namespace renderthreadstate{
    enum STATE
    {
        INIT,
        IDLE,
        STEP,
        DRAW,
    };
}

//put here timing classes and utility functions
//tickables and support for static reflection