#include "Renderer/Public/ArrakisMeshManager.h"

#include "RHI/Public/ArrakisDynamicRHI.h"

#if defined(NDEBUG) && defined(__GNUC__)
#    define U_ASSERT_ONLY __attribute__((unused))
#else
#    define U_ASSERT_ONLY
#endif

ArrakisMeshManager::ArrakisMeshManager(ArrakisDynamicRHI* aRhi) : mRhi(aRhi) {
    //mBuffer = mRhi->RHICreateBuffer(ArrakisBufferType::VERTEX, 0, 0, nullptr);
}

ArrakisMeshManager::~ArrakisMeshManager() {
}

ArrakisMesh* ArrakisMeshManager::Load(const std::string& aFilename) {
    mMeshes.emplace_back(MeshData(std::make_unique<ArrakisMesh>(),
                                  mRhi->RHICreateBuffer(ArrakisBufferType::VERTEX, 0, 0, nullptr)));
    auto& [vMesh, vBuffer] = mMeshes.back();

    float lift = (mMeshes.size() == 1) ? -0.5 : 0.5;
    /*float zscale = 2;

    vMesh->mVertices = {{{0.0f, -0.5f + lift, 0 * zscale}, {0, 0, -1}, {0, 1.f, 0.0f}},
                        {{0.5f, 0.5f + lift, 1 * zscale}, {0, 0, -1}, {0.0f, 0, 1.f}},
                        {{-0.5f, 0.5f + lift, -1 * zscale}, {0, 0, -1}, {1.f, 0.0f, 0}}};*/

    vMesh->mVertices = {
      {{-1, lift, -1}, {0, 1, 0}, {0, 1.f, 0.0f}}, {{1, lift, 1}, {0, 1, 0}, {0.0f, 0, 1.f}},
      {{-1, lift, 1}, {0, 1, 0}, {1.f, 0.0f, 0}},  {{-1, lift, -1}, {0, 1, 0}, {0, 1.f, 0.0f}},
      {{1, lift, 1}, {0, 1, 0}, {0.0f, 0, 1.f}},   {{1, lift, -1}, {0, 1, 0}, {1.f, 0.0f, 0}},
    };
    vBuffer->CreateForType<ArrakisVertex>(vMesh->mVertices.size());

    return vMesh.get();
}

size_t ArrakisMeshManager::GetMeshCount() const {
    return mMeshes.size();
}

ArrakisBuffer* ArrakisMeshManager::GetMeshBuffer(size_t aIndex) const {
    return mMeshes[aIndex].mBuffer;
}

ArrakisMesh* ArrakisMeshManager::GetMesh(size_t aIndex) const {
    return mMeshes[aIndex].mMesh.get();
}

void ArrakisMeshManager::EnsureUploaded() {
    for (auto& [vMesh, vBuffer] : mMeshes) {
        vBuffer->CreateForType<ArrakisVertex>(vMesh->mVertices.size());
        vBuffer->UploadType<ArrakisVertex>(vMesh->mVertices);
    }
    /*std::vector<ArrakisVertex> vVertices;
    for (const auto& itr : mMeshes) {
        vVertices.insert(vVertices.end(), itr->mVertices.cbegin(), itr->mVertices.cend());
    }
    mBuffer->CreateForType<ArrakisVertex>(vVertices.size());
    mBuffer->UploadType<ArrakisVertex>(vVertices);*/
}

/*void ArrakisMeshManager::LoadMeshFromFile()
{
    mModelLoader.LoadAsset("D:/Models/owl.stl");
    mModelLoader.GenerateMesh();
    mPrimitive = mModelLoader.GetPrimitve();//copy it for now
}

void ArrakisMeshManager::GenerateTriangle(const glm::vec3 &aP1, const glm::vec3 &aP2, const glm::vec3 &aP3, const glm::vec3 &aColor, const glm::vec3 &aNormal, uint16_t aMaterial)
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
    mPrimitive.mMaterials.push_back(aMaterial);
    vPos = aP2;
    mPrimitive.mPosition.push_back(vPos);
    mPrimitive.mColor.push_back(vColor);
    mPrimitive.mNormal.push_back(vNormal);
    mPrimitive.mMaterials.push_back(aMaterial);
    vPos = aP3;
    mPrimitive.mPosition.push_back(vPos);
    mPrimitive.mColor.push_back(vColor);
    mPrimitive.mNormal.push_back(vNormal);
    mPrimitive.mMaterials.push_back(aMaterial);
    mPrimitive.mFace.push_back(ArrakisRenderingPrimitive::Face(vIndex+0,vIndex+1,vIndex+2));
}

void ArrakisMeshManager::GenerateQuad(const glm::vec3 &aP1, const glm::vec3 &aP2, const glm::vec3 &aP3, const glm::vec3 &aP4, const glm::vec3 &aColor, const glm::vec3 &aNormal, uint16_t aMaterial)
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
    mPrimitive.mMaterials.push_back(aMaterial);
    vPos = aP2;
    mPrimitive.mPosition.push_back(vPos);
    mPrimitive.mColor.push_back(vColor);
    mPrimitive.mNormal.push_back(vNormal);
    mPrimitive.mMaterials.push_back(aMaterial);
    vPos = aP3;
    mPrimitive.mPosition.push_back(vPos);
    mPrimitive.mColor.push_back(vColor);
    mPrimitive.mNormal.push_back(vNormal);
    mPrimitive.mMaterials.push_back(aMaterial);
    vPos = aP4;
    mPrimitive.mPosition.push_back(vPos);
    mPrimitive.mColor.push_back(vColor);
    mPrimitive.mNormal.push_back(vNormal);
    mPrimitive.mMaterials.push_back(aMaterial);
    if (glm::dot(glm::cross(aP2-aP1, aP3-aP1),aNormal) >= 0) mPrimitive.mFace.push_back(ArrakisRenderingPrimitive::Face(vIndex+0,vIndex+1,vIndex+2));
    else mPrimitive.mFace.push_back(ArrakisRenderingPrimitive::Face(vIndex+1,vIndex+0,vIndex+2));
    if (glm::dot(glm::cross(aP3-aP2, aP4-aP2),aNormal) >= 0) mPrimitive.mFace.push_back(ArrakisRenderingPrimitive::Face(vIndex+1,vIndex+2,vIndex+3));
    else mPrimitive.mFace.push_back(ArrakisRenderingPrimitive::Face(vIndex+2,vIndex+1,vIndex+3));
}

void ArrakisMeshManager::GenerateCornellBox(const glm::vec3 aDim, const glm::vec3 &aOrigin, uint16_t aBaseMaterial, uint16_t aLeftMaterial, uint16_t aRightMaterial)
{
    glm::vec3 vDim = aDim*0.5f;
    GenerateQuad(glm::vec3(-vDim.x,-vDim.y,-vDim.z)+aOrigin, glm::vec3(-vDim.x,vDim.y,-vDim.z)+aOrigin, glm::vec3(-vDim.x,-vDim.y,vDim.z)+aOrigin, glm::vec3(-vDim.x,vDim.y,vDim.z)+aOrigin, glm::vec3(0,1,0), glm::vec3(1,0,0), aRightMaterial);   //right
    GenerateQuad(glm::vec3(vDim.x,-vDim.y,-vDim.z)+aOrigin, glm::vec3(vDim.x,vDim.y,-vDim.z)+aOrigin, glm::vec3(vDim.x,-vDim.y,vDim.z)+aOrigin, glm::vec3(vDim.x,vDim.y,vDim.z)+aOrigin, glm::vec3(1,0,0), glm::vec3(-1,0,0), aLeftMaterial);  //left
    GenerateQuad(glm::vec3(-vDim.x,-vDim.y,-vDim.z)+aOrigin, glm::vec3(vDim.x,-vDim.y,-vDim.z)+aOrigin, glm::vec3(-vDim.x,-vDim.y,vDim.z)+aOrigin, glm::vec3(vDim.x,-vDim.y,vDim.z)+aOrigin, glm::vec3(1,1,1), glm::vec3(0,1,0), aBaseMaterial);   //bottom
    GenerateQuad(glm::vec3(-vDim.x,vDim.y,-vDim.z)+aOrigin, glm::vec3(vDim.x,vDim.y,-vDim.z)+aOrigin, glm::vec3(-vDim.x,vDim.y,vDim.z)+aOrigin, glm::vec3(vDim.x,vDim.y,vDim.z)+aOrigin, glm::vec3(1,1,1), glm::vec3(0,-1,0), aBaseMaterial);   //top
    GenerateQuad(glm::vec3(-vDim.x,-vDim.y,vDim.z)+aOrigin, glm::vec3(vDim.x,-vDim.y,vDim.z)+aOrigin, glm::vec3(-vDim.x,vDim.y,vDim.z)+aOrigin, glm::vec3(vDim.x,vDim.y,vDim.z)+aOrigin, glm::vec3(1,1,1), glm::vec3(0,0,-1), aBaseMaterial);   //back
}

void ArrakisMeshManager::Clear()
{
    mPrimitive.mPosition.resize(0);
    mPrimitive.mNormal.resize(0);
    mPrimitive.mColor.resize(0);
    mPrimitive.mFace.resize(0);
}

void ArrakisMeshManager::GenerateBoundingBox(float aSize, const glm::vec3 &aColor, uint16_t aMaterial)
{
    glm::vec3 vOrigin(0);
    glm::vec3 vDim = glm::vec3(aSize)*0.5f;
    GenerateQuad(glm::vec3(-vDim.x,-vDim.y,-vDim.z)+vOrigin, glm::vec3(-vDim.x,vDim.y,-vDim.z)+vOrigin, glm::vec3(-vDim.x,-vDim.y,vDim.z)+vOrigin, glm::vec3(-vDim.x,vDim.y,vDim.z)+vOrigin, aColor, glm::vec3(1,0,0), aMaterial);   //right
    GenerateQuad(glm::vec3(vDim.x,-vDim.y,-vDim.z)+vOrigin, glm::vec3(vDim.x,vDim.y,-vDim.z)+vOrigin, glm::vec3(vDim.x,-vDim.y,vDim.z)+vOrigin, glm::vec3(vDim.x,vDim.y,vDim.z)+vOrigin, aColor, glm::vec3(-1,0,0), aMaterial);  //left
    GenerateQuad(glm::vec3(-vDim.x,-vDim.y,-vDim.z)+vOrigin, glm::vec3(vDim.x,-vDim.y,-vDim.z)+vOrigin, glm::vec3(-vDim.x,-vDim.y,vDim.z)+vOrigin, glm::vec3(vDim.x,-vDim.y,vDim.z)+vOrigin, aColor, glm::vec3(0,1,0), aMaterial);   //bottom
    GenerateQuad(glm::vec3(-vDim.x,vDim.y,-vDim.z)+vOrigin, glm::vec3(vDim.x,vDim.y,-vDim.z)+vOrigin, glm::vec3(-vDim.x,vDim.y,vDim.z)+vOrigin, glm::vec3(vDim.x,vDim.y,vDim.z)+vOrigin, aColor, glm::vec3(0,-1,0), aMaterial);   //top
    GenerateQuad(glm::vec3(-vDim.x,-vDim.y,vDim.z)+vOrigin, glm::vec3(vDim.x,-vDim.y,vDim.z)+vOrigin, glm::vec3(-vDim.x,vDim.y,vDim.z)+vOrigin, glm::vec3(vDim.x,vDim.y,vDim.z)+vOrigin, aColor, glm::vec3(0,0,-1), aMaterial);   //back
    GenerateQuad(glm::vec3(-vDim.x,-vDim.y,-vDim.z)+vOrigin, glm::vec3(vDim.x,-vDim.y,-vDim.z)+vOrigin, glm::vec3(-vDim.x,vDim.y,-vDim.z)+vOrigin, glm::vec3(vDim.x,vDim.y,-vDim.z)+vOrigin, aColor, glm::vec3(0,0,1), aMaterial);   //front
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
    float s = 0.02f;
    const glm::vec3 vSize(s,s,s);
    for (uint32_t i = 0; i < aCount; ++i) {
        GenerateTriangle(glm::vec3(0,0,0)*vSize, glm::vec3(1,0,0)*vSize, glm::vec3(0,0,1)*vSize, glm::vec3(1, 0, 0), glm::vec3(0,1,0), 0);
        GenerateTriangle(glm::vec3(0,0,0)*vSize, glm::vec3(0,1,0)*vSize, glm::vec3(0,0,1)*vSize, glm::vec3(0, 1, 0), glm::vec3(1,0,0), 0);
        GenerateTriangle(glm::vec3(0,0,0)*vSize, glm::vec3(1,0,0)*vSize, glm::vec3(0,1,0)*vSize, glm::vec3(0, 0, 1), glm::vec3(0,0,1), 0);
    }
    mPhotonSize = aCount;
}
*/