#pragma once

#include <assimp/cimport.h>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <glm/glm.hpp>

#include "ArrakisRenderingPrimitive.h"

/* For testing purposes */
class ArrakisModelLoader
{
public:
    ArrakisModelLoader();

    void LoadAsset(const char* aPath);
    void GenerateMesh();
    const ArrakisRenderingPrimitive GetPrimitve() const;

    ~ArrakisModelLoader();
    
private:
    void GenerateMeshNodes(aiNode* aNode);

    aiLogStream mStream;
    const aiScene* mScene;

    glm::vec3 mSceneMin, mSceneMax, mSceneCenter;
    ArrakisRenderingPrimitive mPrimitive;
};