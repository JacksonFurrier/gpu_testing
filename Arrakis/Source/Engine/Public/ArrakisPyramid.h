#pragma once
#include <array>
#include <vector>

//should be ArrakisPrimitivePyramid
template <class aRenderingPrimitive> //mix-in look a like
class ArrakisPyramid{
public:
    ArrakisPyramid(aRenderingPrimitive& aPrimitive)
    {
        const std::vector< std::array<float, 6> > vVertices = {
            { 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f },
            { -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f },
            { 1.0f, -1.0f, -1.0f, 1.0f, -1.0f, -1.0f },
            { 1.0f, 1.0f, -1.0f, 1.0f, 1.0f, -1.0f },
            { -1.0f, 1.0f, -1.0f, -1.0f, 1.0f, -1.0f },
        };

        const std::vector< std::array<int, 3> > vFaces = {
            { 0, 1, 2 },
            { 0, 2, 3 },
            { 0, 3, 4 },
            { 0, 4, 1 },
            { 1, 4, 3 },
            { 1, 3, 2 },
        };
        aPrimitive.Build(vVertices, vFaces);
    }
};