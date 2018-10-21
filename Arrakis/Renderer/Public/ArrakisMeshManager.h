#pragma once

#include <memory>
#include <vector>

#include "Core/Public/Scene/ArrakisMesh.h"
#include "Core/Public/UniquePtr.h"
#include "RHI/Public/ArrakisBuffer.h"
#include "Renderer/Public/ArrakisShaderTypes.h"

class ArrakisDynamicRHI;

class ArrakisMeshManager
{
  public:
    ArrakisMeshManager(ArrakisDynamicRHI* aRhi);
    ~ArrakisMeshManager();

    std::vector<ArrakisVertex> Load(const std::string& aFilename);

    void EnsureUploaded();

    //void LoadMeshFromFile();
    std::vector<ArrakisVertex> GenerateCornellBox(const AML::vec3 aDim, const AML::vec3& aOrigin,
                                                  uint16_t aBaseMaterial, uint16_t aLeftMaterial,
                                                  uint16_t aRightMaterial);
    // void FillScreenWithMesh();
    std::vector<ArrakisVertex> GenerateBoundingBox(float aSize, const AML::vec3& aColor,
                                                   uint16_t aMaterial = 0);
    void Clear();

    std::vector<ArrakisVertex> GenerateTriangle(const AML::vec3& aP1, const AML::vec3& aP2,
                                                const AML::vec3& aP3, const AML::vec3& aColor,
                                                const AML::vec3& aNormal, uint16_t aMaterial);
    std::vector<ArrakisVertex> GenerateQuad(const AML::vec3& aP1, const AML::vec3& aP2,
                                            const AML::vec3& aP3, const AML::vec3& aP4,
                                            const AML::vec3& aColor, const AML::vec3& aNormal,
                                            uint16_t aMaterial);

    /*using MESH = ArrakisRenderingPrimitive::PRIMITIVE;
    using Position = ArrakisRenderingPrimitive::Position;
    using Normal = ArrakisRenderingPrimitive::Normal;
    using Face = ArrakisRenderingPrimitive::Face;
    using Color = ArrakisRenderingPrimitive::Color;

    ArrakisMeshManager(MESH aPrimitive) : mPrimitive(aPrimitive) {}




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

    ArrakisMesh* AddVertices(const std::vector<ArrakisVertex>& aVertices);

  private:
    struct MeshData
    {
        std::unique_ptr<ArrakisMesh> mMesh;
        UniquePtr<ArrakisBuffer> mBuffer;
        MeshData(std::unique_ptr<ArrakisMesh>&& aMesh, UniquePtr<ArrakisBuffer>&& aBuffer)
          : mMesh(std::move(aMesh)), mBuffer(std::move(aBuffer)) {}
    };

    std::vector<MeshData> mMeshes;

    //ArrakisBuffer* mBuffer;
    //ArrakisModelLoader mModelLoader;

  private:
    ArrakisDynamicRHI* mRhi;
};
