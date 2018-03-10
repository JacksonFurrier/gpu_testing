#include "ArrakisMeshManager.h"

#if defined(NDEBUG) && defined(__GNUC__)
#define U_ASSERT_ONLY __attribute__((unused))
#else
#define U_ASSERT_ONLY
#endif

void ArrakisMeshManager::LoadMeshFromFile()
{
    mModelLoader.LoadAsset("D:/Models/owl.stl");
    mModelLoader.GenerateMesh();
    mPrimitive = mModelLoader.GetPrimitve();//copy it for now
}

void ArrakisMeshManager::GenerateTriangle(const glm::vec3 &aP1, const glm::vec3 &aP2, const glm::vec3 &aP3, const glm::vec3 &aColor, const glm::vec3 &aNormal)
{
    uint32_t vIndex = mPrimitive.mPosition.size();
    Normal vNormal;
    vNormal = aNormal;
    Color vColor;
    vColor = aColor;
    Position vPos;
    vPos = aP1;
    mPrimitive.mPosition.push_back(vPos);
    mPrimitive.mColor.push_back(vColor);
    mPrimitive.mNormal.push_back(vNormal);
    vPos = aP2;
    mPrimitive.mPosition.push_back(vPos);
    mPrimitive.mColor.push_back(vColor);
    mPrimitive.mNormal.push_back(vNormal);
    vPos = aP3;
    mPrimitive.mPosition.push_back(vPos);
    mPrimitive.mColor.push_back(vColor);
    mPrimitive.mNormal.push_back(vNormal);
    mPrimitive.mFace.push_back(ArrakisRenderingPrimitive::Face(vIndex+0,vIndex+1,vIndex+2));
}

void ArrakisMeshManager::GenerateQuad(const glm::vec3 &aP1, const glm::vec3 &aP2, const glm::vec3 &aP3, const glm::vec3 &aP4, const glm::vec3 &aColor, const glm::vec3 &aNormal)
{
    uint32_t vIndex = mPrimitive.mPosition.size();
    Normal vNormal;
    vNormal = aNormal;
    Color vColor;
    vColor = aColor;
    Position vPos;
    vPos = aP1;
    mPrimitive.mPosition.push_back(vPos);
    mPrimitive.mColor.push_back(vColor);
    mPrimitive.mNormal.push_back(vNormal);
    vPos = aP2;
    mPrimitive.mPosition.push_back(vPos);
    mPrimitive.mColor.push_back(vColor);
    mPrimitive.mNormal.push_back(vNormal);
    vPos = aP3;
    mPrimitive.mPosition.push_back(vPos);
    mPrimitive.mColor.push_back(vColor);
    mPrimitive.mNormal.push_back(vNormal);
    vPos = aP4;
    mPrimitive.mPosition.push_back(vPos);
    mPrimitive.mColor.push_back(vColor);
    mPrimitive.mNormal.push_back(vNormal);
    mPrimitive.mFace.push_back(ArrakisRenderingPrimitive::Face(vIndex+0,vIndex+1,vIndex+2));
    mPrimitive.mFace.push_back(ArrakisRenderingPrimitive::Face(vIndex+1,vIndex+2,vIndex+3));
}

void ArrakisMeshManager::GenerateCornellBox(const glm::vec3 aDim, const glm::vec3 &aOrigin)
{
    glm::vec3 vDim = aDim*0.5f;
    GenerateQuad(glm::vec3(-vDim.x,-vDim.y,-vDim.z)+aOrigin, glm::vec3(-vDim.x,vDim.y,-vDim.z)+aOrigin, glm::vec3(-vDim.x,-vDim.y,vDim.z)+aOrigin, glm::vec3(-vDim.x,vDim.y,vDim.z)+aOrigin, glm::vec3(1,0,0), glm::vec3(1,0,0));   //left
    GenerateQuad(glm::vec3(vDim.x,-vDim.y,-vDim.z)+aOrigin, glm::vec3(vDim.x,vDim.y,-vDim.z)+aOrigin, glm::vec3(vDim.x,-vDim.y,vDim.z)+aOrigin, glm::vec3(vDim.x,vDim.y,vDim.z)+aOrigin, glm::vec3(0,0,1), glm::vec3(-1,0,0));  //right
    GenerateQuad(glm::vec3(-vDim.x,-vDim.y,-vDim.z)+aOrigin, glm::vec3(vDim.x,-vDim.y,-vDim.z)+aOrigin, glm::vec3(-vDim.x,-vDim.y,vDim.z)+aOrigin, glm::vec3(vDim.x,-vDim.y,vDim.z)+aOrigin, glm::vec3(0,1,0), glm::vec3(0,1,0));   //bottom
    GenerateQuad(glm::vec3(-vDim.x,vDim.y,-vDim.z)+aOrigin, glm::vec3(vDim.x,vDim.y,-vDim.z)+aOrigin, glm::vec3(-vDim.x,vDim.y,vDim.z)+aOrigin, glm::vec3(vDim.x,vDim.y,vDim.z)+aOrigin, glm::vec3(1,1,1), glm::vec3(0,-1,0));   //top
    GenerateQuad(glm::vec3(-vDim.x,-vDim.y,vDim.z)+aOrigin, glm::vec3(vDim.x,-vDim.y,vDim.z)+aOrigin, glm::vec3(-vDim.x,vDim.y,vDim.z)+aOrigin, glm::vec3(vDim.x,vDim.y,vDim.z)+aOrigin, glm::vec3(1,1,1), glm::vec3(0,0,-1));   //back
}

void ArrakisMeshManager::Clear()
{
    mPrimitive.mPosition.resize(0);
    mPrimitive.mNormal.resize(0);
    mPrimitive.mColor.resize(0);
    mPrimitive.mFace.resize(0);
}

void ArrakisMeshManager::GenerateBoundingBox(float aSize, const glm::vec3 &aColor)
{
    int vIndex = mPrimitive.mPosition.size();
    mPrimitive.mPosition.resize(vIndex+8);
    mPrimitive.mNormal.resize(vIndex+8);
    mPrimitive.mColor.resize(vIndex+8);
    for (uint32_t i = 0; i < 8; ++i) {
        glm::vec3 vPos = aSize * (glm::vec3(i % 2, (i/2) % 2, (i/4) % 2) - glm::vec3(0.5f));
        mPrimitive.mPosition[vIndex+i] = vPos;
        mPrimitive.mNormal[vIndex+i] = glm::normalize(-vPos);
        mPrimitive.mColor[vIndex+i] = aColor;
    }
    mPrimitive.mFace.push_back(ArrakisRenderingPrimitive::Face(vIndex+0,vIndex+1,vIndex+2)); //front
    mPrimitive.mFace.push_back(ArrakisRenderingPrimitive::Face(vIndex+3,vIndex+1,vIndex+2));

    mPrimitive.mFace.push_back(ArrakisRenderingPrimitive::Face(vIndex+4,vIndex+5,vIndex+6)); //back
    mPrimitive.mFace.push_back(ArrakisRenderingPrimitive::Face(vIndex+7,vIndex+5,vIndex+6));

    mPrimitive.mFace.push_back(ArrakisRenderingPrimitive::Face(vIndex+0,vIndex+1,vIndex+4)); //top
    mPrimitive.mFace.push_back(ArrakisRenderingPrimitive::Face(vIndex+5,vIndex+1,vIndex+4));

    mPrimitive.mFace.push_back(ArrakisRenderingPrimitive::Face(vIndex+2,vIndex+3,vIndex+6)); //bottom
    mPrimitive.mFace.push_back(ArrakisRenderingPrimitive::Face(vIndex+7,vIndex+3,vIndex+6));

    mPrimitive.mFace.push_back(ArrakisRenderingPrimitive::Face(vIndex+0,vIndex+2,vIndex+4)); //left
    mPrimitive.mFace.push_back(ArrakisRenderingPrimitive::Face(vIndex+6,vIndex+2,vIndex+4));

    mPrimitive.mFace.push_back(ArrakisRenderingPrimitive::Face(vIndex+1,vIndex+3,vIndex+5)); //right
    mPrimitive.mFace.push_back(ArrakisRenderingPrimitive::Face(vIndex+7,vIndex+3,vIndex+5));
}

void ArrakisMeshManager::FillScreenWithMesh()
{

    uint32_t vIndex = mPrimitive.mPosition.size();
    uint32_t vFaceIndex = mPrimitive.mFace.size();

    mPrimitive.mPosition.resize(3+vIndex);
    mPrimitive.mNormal.resize(3+vIndex);
    mPrimitive.mColor.resize(3+vIndex);
    mPrimitive.mFace.resize(1+vFaceIndex);

    mPrimitive.mPosition[0+vIndex].x = -2;
    mPrimitive.mPosition[0+vIndex].y = -2;
    mPrimitive.mPosition[0+vIndex].z = 2;

    mPrimitive.mPosition[1+vIndex].x = 10;
    mPrimitive.mPosition[1+vIndex].y = -2;
    mPrimitive.mPosition[1+vIndex].z = 2;

    mPrimitive.mPosition[2+vIndex].x = -2;
    mPrimitive.mPosition[2+vIndex].y = 10;
    mPrimitive.mPosition[2+vIndex].z = 2;

    mPrimitive.mColor[0+vIndex].r = 1;
    mPrimitive.mColor[0+vIndex].g = 0;
    mPrimitive.mColor[0+vIndex].b = 0;

    mPrimitive.mColor[1+vIndex].r = 0;
    mPrimitive.mColor[1+vIndex].g = 1;
    mPrimitive.mColor[1+vIndex].b = 0;

    mPrimitive.mColor[2+vIndex].r = 0;
    mPrimitive.mColor[2+vIndex].g = 0;
    mPrimitive.mColor[2+vIndex].b = 1;

    for (int i = 0; i < 3; ++i) {

        mPrimitive.mNormal[i+vIndex].x = mPrimitive.mNormal[i+vIndex].y = 0;
        mPrimitive.mNormal[i+vIndex].z = 1;

    }

    mPrimitive.mFace[vFaceIndex].v0 = 0;
    mPrimitive.mFace[vFaceIndex].v1 = 1;
    mPrimitive.mFace[vFaceIndex].v2 = 2;
}

void ArrakisMeshManager::GeneratePhotons(uint32_t aCount)
{
    assert(mPhotonSize == 0);
    mPhotonOffset = mPrimitive.mFace.size();
    const glm::vec3 vSize(0.02f,0.02f,0.02f);
    for (uint32_t i = 0; i < aCount; ++i) {
        GenerateTriangle(glm::vec3(0,0,0)*vSize, glm::vec3(1,0,0)*vSize, glm::vec3(0,0,1)*vSize, glm::vec3(1, 0.7f, 0.1f), glm::vec3(0,1,0));
        GenerateTriangle(glm::vec3(0,0,0)*vSize, glm::vec3(0,1,0)*vSize, glm::vec3(0,0,1)*vSize, glm::vec3(1, 0.7f, 0.1f), glm::vec3(1,0,0));
        GenerateTriangle(glm::vec3(0,0,0)*vSize, glm::vec3(1,0,0)*vSize, glm::vec3(0,1,0)*vSize, glm::vec3(1, 0.7f, 0.1f), glm::vec3(0,0,1));
    }
    mPhotonSize = aCount;
}

void ArrakisMeshManager::UpdatePhotons(const std::vector<glm::vec3> &aBuffer)
{
    /*for (uint32_t i = mPhotonOffset; i < mPhotonEnd; ++i) {
        auto &f = mPhotonOffset.mFace[i];
        mPrimitive.mPosition[f.v0] = aBuffer
    }*/
    for (uint32_t i = 0; i < mPhotonSize; ++i) {
        for (uint32_t j = 0; j < 3; ++j) {
            auto &f = mPrimitive.mFace[mPhotonOffset + i*3 + j];
            glm::vec3 v0(mPrimitive.mPosition[f.v0].x, mPrimitive.mPosition[f.v0].y, mPrimitive.mPosition[f.v0].z);
            glm::vec3 v1(mPrimitive.mPosition[f.v1].x, mPrimitive.mPosition[f.v1].y, mPrimitive.mPosition[f.v1].z);
            glm::vec3 v2(mPrimitive.mPosition[f.v2].x, mPrimitive.mPosition[f.v2].y, mPrimitive.mPosition[f.v2].z);
            v1 = v1 - v0 + aBuffer[i];
            v2 = v2 - v0 + aBuffer[i];
            v0 = aBuffer[i];
            mPrimitive.mPosition[f.v1] = v1;
            mPrimitive.mPosition[f.v2] = v2;
            mPrimitive.mPosition[f.v0] = v0;
        }
    }
}