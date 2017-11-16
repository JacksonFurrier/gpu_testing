#pragma once

#include <vector>
#include "ArrakisRenderingPrimitive.h"
#include "ArrakisModelLoader.h"

class ArrakisMeshManager {
public:

    using MESH = ArrakisRenderingPrimitive::PRIMITIVE;
    using Position = ArrakisRenderingPrimitive::Position;
    using Normal = ArrakisRenderingPrimitive::Normal;
    using Face = ArrakisRenderingPrimitive::Face;
    using Color = ArrakisRenderingPrimitive::Color;

    ArrakisMeshManager(MESH aPrimitive) : mPrimitive(aPrimitive) {}

    void LoadMeshFromFile();
    void GenerateCornellBox(const glm::vec3 aDim, const glm::vec3 &aOrigin);
    void FillScreenWithMesh();
    void GenerateBoundingBox(float aSize, const glm::vec3 &aColor);
    void Clear();

    void GenerateTriangle(const glm::vec3 &aP1, const glm::vec3 &aP2, const glm::vec3 &aP3, const glm::vec3 &aColor, const glm::vec3 &aNormal);
    void GenerateQuad(const glm::vec3 &aP1, const glm::vec3 &aP2, const glm::vec3 &aP3, const glm::vec3 &aP4, const glm::vec3 &aColor, const glm::vec3 &aNormal);

    ArrakisRenderingPrimitive& GetPrimitives() {return mPrimitive;}
    const ArrakisRenderingPrimitive& GetPrimitives() const {return mPrimitive;}

private:

    ArrakisRenderingPrimitive mPrimitive;
    ArrakisModelLoader mModelLoader;

};

