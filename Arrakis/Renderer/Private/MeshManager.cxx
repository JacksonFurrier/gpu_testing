#include "Renderer/Public/MeshManager.h"

#include "RHI/Public/DynamicRHI.h"

#if defined(NDEBUG) && defined(__GNUC__)
#    define U_ASSERT_ONLY __attribute__((unused))
#else
#    define U_ASSERT_ONLY
#endif

MeshManager::MeshManager(DynamicRHI* aRhi) : mRhi(aRhi) {
    //mBuffer = mRhi->RHICreateBuffer(BufferType::VERTEX, 0, 0, nullptr);
}

MeshManager::~MeshManager() {
}

std::vector<Vertex> MeshManager::Load(const std::string& aFilename) {
    float lift = (mMeshes.size() == 1) ? -0.5 : 0.5;
    /*float zscale = 2;

    vMesh->mVertices = {{{0.0f, -0.5f + lift, 0 * zscale}, {0, 0, -1}, {0, 1.f, 0.0f}},
                        {{0.5f, 0.5f + lift, 1 * zscale}, {0, 0, -1}, {0.0f, 0, 1.f}},
                        {{-0.5f, 0.5f + lift, -1 * zscale}, {0, 0, -1}, {1.f, 0.0f, 0}}};*/

    return {
      {{-1, lift, -1}, {0, 1, 0}, {0, 1.f, 0.0f}}, {{1, lift, 1}, {0, 1, 0}, {0.0f, 0, 1.f}},
      {{-1, lift, 1}, {0, 1, 0}, {1.f, 0.0f, 0}},  {{-1, lift, -1}, {0, 1, 0}, {0, 1.f, 0.0f}},
      {{1, lift, 1}, {0, 1, 0}, {0.0f, 0, 1.f}},   {{1, lift, -1}, {0, 1, 0}, {1.f, 0.0f, 0}},
    };
}

size_t MeshManager::GetMeshCount() const {
    return mMeshes.size();
}

Buffer* MeshManager::GetMeshBuffer(size_t aIndex) const {
    return mMeshes[aIndex].mBuffer.get();
}

Mesh* MeshManager::GetMesh(size_t aIndex) const {
    return mMeshes[aIndex].mMesh.get();
}

void MeshManager::EnsureUploaded() {
    for (auto& [vMesh, vBuffer] : mMeshes) {
        vBuffer->CreateForType<Vertex>(vMesh->mVertices.size());
        vBuffer->UploadType<Vertex>(vMesh->mVertices);
    }
    /*std::vector<Vertex> vVertices;
    for (const auto& itr : mMeshes) {
        vVertices.insert(vVertices.end(), itr->mVertices.cbegin(), itr->mVertices.cend());
    }
    mBuffer->CreateForType<Vertex>(vVertices.size());
    mBuffer->UploadType<Vertex>(vVertices);*/
}

// void MeshManager::LoadMeshFromFile() {
//     // mModelLoader.LoadAsset("D:/Models/owl.stl");
//     // mModelLoader.GenerateMesh();
//     // mPrimitive = mModelLoader.GetPrimitve();  //copy it for now
// }

Mesh* MeshManager::AddVertices(const std::vector<Vertex>& aVertices) {
    mMeshes.emplace_back(MeshData(std::make_unique<Mesh>(),
                                  mRhi->RHICreateBuffer(BufferType::VERTEX, 0, 0, nullptr)));
    auto& [vMesh, vBuffer] = mMeshes.back();

    vMesh->mVertices = aVertices;

    vBuffer->CreateForType<Vertex>(vMesh->mVertices.size());

    return vMesh.get();
}

std::vector<Vertex> MeshManager::GenerateTriangle(
  const AML::vec3& aP1, const AML::vec3& aP2, const AML::vec3& aP3, const AML::vec3& aColor,
  const AML::vec3& aNormal, uint16_t aMaterial) {
    return {{aP1, aNormal, aColor}, {aP2, aNormal, aColor}, {aP3, aNormal, aColor}};
}

std::vector<Vertex> MeshManager::GenerateQuad(
  const AML::vec3& aP1, const AML::vec3& aP2, const AML::vec3& aP3, const AML::vec3& aP4,
  const AML::vec3& aColor, const AML::vec3& aNormal, uint16_t aMaterial) {
    return {{aP1, aNormal, aColor}, {aP2, aNormal, aColor}, {aP3, aNormal, aColor},
            {aP3, aNormal, aColor}, {aP2, aNormal, aColor}, {aP4, aNormal, aColor}};
}

std::vector<Vertex> MeshManager::GenerateCornellBox(const AML::vec3 aDim,
                                                                  const AML::vec3& aOrigin,
                                                                  uint16_t aBaseMaterial,
                                                                  uint16_t aLeftMaterial,
                                                                  uint16_t aRightMaterial) {
    std::vector<Vertex> ret;
    auto append = [&ret](const std::vector<Vertex>& v) {
        ret.insert(ret.end(), std::begin(v), std::end(v));
    };
    AML::vec3 vDim = aDim * 0.5f;
    append(GenerateQuad(
      AML::vec3(-vDim.x, -vDim.y, -vDim.z) + aOrigin, AML::vec3(-vDim.x, vDim.y, -vDim.z) + aOrigin,
      AML::vec3(-vDim.x, -vDim.y, vDim.z) + aOrigin, AML::vec3(-vDim.x, vDim.y, vDim.z) + aOrigin,
      AML::vec3(0, 1, 0), AML::vec3(1, 0, 0), aRightMaterial));  //right
    append(GenerateQuad(
      AML::vec3(vDim.x, -vDim.y, vDim.z) + aOrigin, AML::vec3(vDim.x, vDim.y, vDim.z) + aOrigin,
      AML::vec3(vDim.x, -vDim.y, -vDim.z) + aOrigin, AML::vec3(vDim.x, vDim.y, -vDim.z) + aOrigin,
      AML::vec3(1, 0, 0), AML::vec3(-1, 0, 0), aLeftMaterial));  //left
    append(GenerateQuad(
      AML::vec3(-vDim.x, -vDim.y, vDim.z) + aOrigin, AML::vec3(vDim.x, -vDim.y, vDim.z) + aOrigin,
      AML::vec3(-vDim.x, -vDim.y, -vDim.z) + aOrigin, AML::vec3(vDim.x, -vDim.y, -vDim.z) + aOrigin,
      AML::vec3(1, 1, 1), AML::vec3(0, 1, 0), aBaseMaterial));  //bottom
    append(GenerateQuad(
      AML::vec3(-vDim.x, vDim.y, -vDim.z) + aOrigin, AML::vec3(vDim.x, vDim.y, -vDim.z) + aOrigin,
      AML::vec3(-vDim.x, vDim.y, vDim.z) + aOrigin, AML::vec3(vDim.x, vDim.y, vDim.z) + aOrigin,
      AML::vec3(1, 1, 1), AML::vec3(0, -1, 0), aBaseMaterial));  //top
    append(GenerateQuad(
      AML::vec3(-vDim.x, vDim.y, vDim.z) + aOrigin, AML::vec3(vDim.x, vDim.y, vDim.z) + aOrigin,
      AML::vec3(-vDim.x, -vDim.y, vDim.z) + aOrigin, AML::vec3(vDim.x, -vDim.y, vDim.z) + aOrigin,
      AML::vec3(1, 1, 1), AML::vec3(0, 0, -1), aBaseMaterial));  //back
    return ret;
}

void MeshManager::Clear() {
    // mPrimitive.mPosition.resize(0);
    // mPrimitive.mNormal.resize(0);
    // mPrimitive.mColor.resize(0);
    // mPrimitive.mFace.resize(0);
}

std::vector<Vertex> MeshManager::GenerateBoundingBox(float aSize,
                                                                   const AML::vec3& aColor,
                                                                   uint16_t aMaterial) {
    std::vector<Vertex> ret;
    auto append = [&ret](const std::vector<Vertex>& v) {
        ret.insert(ret.end(), std::begin(v), std::end(v));
    };
    AML::vec3 vOrigin(0);
    AML::vec3 vDim = AML::vec3(aSize) * 0.5f;
    append(GenerateQuad(AML::vec3(-vDim.x, -vDim.y, -vDim.z) + vOrigin,
                        AML::vec3(-vDim.x, vDim.y, -vDim.z) + vOrigin,
                        AML::vec3(-vDim.x, -vDim.y, vDim.z) + vOrigin,
                        AML::vec3(-vDim.x, vDim.y, vDim.z) + vOrigin, aColor, AML::vec3(1, 0, 0),
                        aMaterial));  //right
    append(GenerateQuad(
      AML::vec3(vDim.x, -vDim.y, vDim.z) + vOrigin, AML::vec3(vDim.x, vDim.y, vDim.z) + vOrigin,
      AML::vec3(vDim.x, -vDim.y, -vDim.z) + vOrigin, AML::vec3(vDim.x, vDim.y, -vDim.z) + vOrigin,
      aColor, AML::vec3(-1, 0, 0), aMaterial));  //left
    append(GenerateQuad(AML::vec3(-vDim.x, -vDim.y, vDim.z) + vOrigin,
                        AML::vec3(vDim.x, -vDim.y, vDim.z) + vOrigin,
                        AML::vec3(-vDim.x, -vDim.y, -vDim.z) + vOrigin,
                        AML::vec3(vDim.x, -vDim.y, -vDim.z) + vOrigin, aColor, AML::vec3(0, 1, 0),
                        aMaterial));  //bottom
    append(GenerateQuad(
      AML::vec3(-vDim.x, vDim.y, -vDim.z) + vOrigin, AML::vec3(vDim.x, vDim.y, -vDim.z) + vOrigin,
      AML::vec3(-vDim.x, vDim.y, vDim.z) + vOrigin, AML::vec3(vDim.x, vDim.y, vDim.z) + vOrigin,
      aColor, AML::vec3(0, -1, 0), aMaterial));  //top
    append(GenerateQuad(
      AML::vec3(-vDim.x, vDim.y, vDim.z) + vOrigin, AML::vec3(vDim.x, vDim.y, vDim.z) + vOrigin,
      AML::vec3(-vDim.x, -vDim.y, vDim.z) + vOrigin, AML::vec3(vDim.x, -vDim.y, vDim.z) + vOrigin,
      aColor, AML::vec3(0, 0, -1), aMaterial));  //back
    append(GenerateQuad(AML::vec3(-vDim.x, -vDim.y, -vDim.z) + vOrigin,
                        AML::vec3(vDim.x, -vDim.y, -vDim.z) + vOrigin,
                        AML::vec3(-vDim.x, vDim.y, -vDim.z) + vOrigin,
                        AML::vec3(vDim.x, vDim.y, -vDim.z) + vOrigin, aColor, AML::vec3(0, 0, 1),
                        aMaterial));  //front
    return ret;
}
/*
void MeshManager::FillScreenWithMesh() {
    uint32_t vIndex = mPrimitive.mPosition.size();
    uint32_t vFaceIndex = mPrimitive.mFace.size();

    mPrimitive.mPosition.resize(3 + vIndex);
    mPrimitive.mNormal.resize(3 + vIndex);
    mPrimitive.mColor.resize(3 + vIndex);
    mPrimitive.mFace.resize(1 + vFaceIndex);

    mPrimitive.mPosition[0 + vIndex].x = -2;
    mPrimitive.mPosition[0 + vIndex].y = -2;
    mPrimitive.mPosition[0 + vIndex].z = 2;

    mPrimitive.mPosition[1 + vIndex].x = 10;
    mPrimitive.mPosition[1 + vIndex].y = -2;
    mPrimitive.mPosition[1 + vIndex].z = 2;

    mPrimitive.mPosition[2 + vIndex].x = -2;
    mPrimitive.mPosition[2 + vIndex].y = 10;
    mPrimitive.mPosition[2 + vIndex].z = 2;

    mPrimitive.mColor[0 + vIndex].r = 1;
    mPrimitive.mColor[0 + vIndex].g = 0;
    mPrimitive.mColor[0 + vIndex].b = 0;

    mPrimitive.mColor[1 + vIndex].r = 0;
    mPrimitive.mColor[1 + vIndex].g = 1;
    mPrimitive.mColor[1 + vIndex].b = 0;

    mPrimitive.mColor[2 + vIndex].r = 0;
    mPrimitive.mColor[2 + vIndex].g = 0;
    mPrimitive.mColor[2 + vIndex].b = 1;

    for (int i = 0; i < 3; ++i) {
        mPrimitive.mNormal[i + vIndex].x = mPrimitive.mNormal[i + vIndex].y = 0;
        mPrimitive.mNormal[i + vIndex].z = 1;
    }

    mPrimitive.mFace[vFaceIndex].v0 = 0;
    mPrimitive.mFace[vFaceIndex].v1 = 1;
    mPrimitive.mFace[vFaceIndex].v2 = 2;
}

void MeshManager::GeneratePhotons(uint32_t aCount)
{
    assert(mPhotonSize == 0);
    mPhotonOffset = mPrimitive.mFace.size();
    float s = 0.02f;
    const AML::vec3 vSize(s,s,s);
    for (uint32_t i = 0; i < aCount; ++i) {
        GenerateTriangle(AML::vec3(0,0,0)*vSize, AML::vec3(1,0,0)*vSize, AML::vec3(0,0,1)*vSize, AML::vec3(1, 0, 0), AML::vec3(0,1,0), 0);
        GenerateTriangle(AML::vec3(0,0,0)*vSize, AML::vec3(0,1,0)*vSize, AML::vec3(0,0,1)*vSize, AML::vec3(0, 1, 0), AML::vec3(1,0,0), 0);
        GenerateTriangle(AML::vec3(0,0,0)*vSize, AML::vec3(1,0,0)*vSize, AML::vec3(0,1,0)*vSize, AML::vec3(0, 0, 1), AML::vec3(0,0,1), 0);
    }
    mPhotonSize = aCount;
}
*/