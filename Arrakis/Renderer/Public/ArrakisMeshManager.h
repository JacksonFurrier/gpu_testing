#pragma once

#include <memory>
#include <vector>

#include "Core/Public/Scene/ArrakisMesh.h"
#include "RHI/Public/ArrakisBuffer.h"

class ArrakisDynamicRHI;

class ArrakisMeshManager
{
  public:
    ArrakisMeshManager(ArrakisDynamicRHI* aRhi);
    ~ArrakisMeshManager();

    ArrakisMesh* Load(const std::string& aFilename);

    void EnsureUploaded();

    /*using MESH = ArrakisRenderingPrimitive::PRIMITIVE;
    using Position = ArrakisRenderingPrimitive::Position;
    using Normal = ArrakisRenderingPrimitive::Normal;
    using Face = ArrakisRenderingPrimitive::Face;
    using Color = ArrakisRenderingPrimitive::Color;

    ArrakisMeshManager(MESH aPrimitive) : mPrimitive(aPrimitive) {}

    void LoadMeshFromFile();
    void GenerateCornellBox(const glm::vec3 aDim, const glm::vec3 &aOrigin, uint16_t aBaseMaterial, uint16_t aLeftMaterial, uint16_t aRightMaterial);
    void FillScreenWithMesh();
    void GenerateBoundingBox(float aSize, const glm::vec3 &aColor, uint16_t aMaterial = 0);
    void Clear();

    void GenerateTriangle(const glm::vec3 &aP1, const glm::vec3 &aP2, const glm::vec3 &aP3, const glm::vec3 &aColor, const glm::vec3 &aNormal, uint16_t aMaterial);
    void GenerateQuad(const glm::vec3 &aP1, const glm::vec3 &aP2, const glm::vec3 &aP3, const glm::vec3 &aP4, const glm::vec3 &aColor, const glm::vec3 &aNormal, uint16_t aMaterial);



    //------------------------ start photon testing ------------------------
    void GeneratePhotons(uint32_t aCount);
    int32_t mPhotonOffset = -1;
    uint32_t mPhotonSize = 0;
    //------------------------  end  photon testing ------------------------

    ArrakisRenderingPrimitive& GetPrimitives() {return mPrimitive;}
    const ArrakisRenderingPrimitive& GetPrimitives() const {return mPrimitive;}
    uint32_t GetNumPrimitives() const {return mPhotonOffset >= 0 ? mPhotonOffset : mPrimitive.mFace.size();}
    bool DoesHavePhotons() const {return mPhotonSize > 0;}

    ArrakisRenderingPrimitive mPrimitive;*/

    size_t GetMeshCount() const;
    ArrakisBuffer* GetMeshBuffer(size_t aIndex) const;
    ArrakisMesh* GetMesh(size_t aIndex) const;

  private:
    struct MeshData
    {
        std::unique_ptr<ArrakisMesh> mMesh;
        ArrakisBuffer* mBuffer;
        MeshData(std::unique_ptr<ArrakisMesh>&& aMesh, ArrakisBuffer* aBuffer)
          : mMesh(std::move(aMesh)), mBuffer(aBuffer) {}
    };

    std::vector<MeshData> mMeshes;

    //ArrakisBuffer* mBuffer;
    //ArrakisModelLoader mModelLoader;

  private:
    ArrakisDynamicRHI* mRhi;
};
