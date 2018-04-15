#pragma once
#include <vector>
#include "glm/glm.hpp"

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
        Position& operator=(const glm::vec3 &v) {x = v.x; y = v.y; z = v.z; return *this;}
    };

    struct Normal {
        float x;
        float y;
        float z;
        Normal& operator=(const glm::vec3 &v) {x = v.x; y = v.y; z = v.z; return *this;}
    };

    struct Face {
        int v0;
        int v1;
        int v2;
        Face() {}
        Face(int aV0, int aV1, int aV2) : v0(aV0), v1(aV1), v2(aV2) {}
    };

    struct Color {
        float r;
        float g;
        float b;
        Color& operator=(const glm::vec3 &v) {r = v.x; g = v.y; b = v.z; return *this;}
    };

	PRIMITIVE mPrimitive;
	
    std::vector<Position> mPosition;
    std::vector<Normal> mNormal;
    std::vector<Color> mColor;
    std::vector<Face> mFace;
    std::vector<uint16_t> mMaterials;
};
