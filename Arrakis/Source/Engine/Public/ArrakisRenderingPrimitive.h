#pragma once
#include <vector>

class ArrakisRenderingPrimitive{ //we break the rule AOI, now for fast design and implementation
public:
    enum class PRIMITIVE
    {
        CUBE,
        PYRAMID,
        ICOSPHERE,
        ARRAKIS,	
    };


    ArrakisRenderingPrimitive(PRIMITIVE aPrimitive) : mPrimitive(aPrimitive)
    {
    }
	
    struct Position {
        float x;
        float y;
        float z;
    };

    struct Normal {
        float x;
        float y;
        float z;
    };

    struct Face {
        int v0;
        int v1;
        int v2;
    };

    struct Color {
        float r;
        float g;
        float b;
    };

	PRIMITIVE mPrimitive;
	
    std::vector<Position> mPosition;
    std::vector<Normal> mNormal;
    std::vector<Color> mColor;
    std::vector<Face> mFace;
};
