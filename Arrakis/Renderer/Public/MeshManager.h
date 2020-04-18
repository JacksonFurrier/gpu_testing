#pragma once

#include <memory>
#include <vector>
#include <string>

#include "Core/Public/Scene/Mesh.h"
#include "Core/Public/UniquePtr.h"
#include "RHI/Public/Buffer.h"
#include "Renderer/Public/ShaderTypes.h"

class DynamicRHI;

class MeshManager
{
  public:
    MeshManager(DynamicRHI* aRhi);
    ~MeshManager();

    std::vector<Vertex> Load(const std::string& aFilename);

    void EnsureUploaded();

    //void LoadMeshFromFile();
    std::vector<Vertex> GenerateCornellBox(const AML::vec3 aDim, const AML::vec3& aOrigin,
                                                  uint16_t aBaseMaterial, uint16_t aLeftMaterial,
                                                  uint16_t aRightMaterial);
    // void FillScreenWithMesh();
    std::vector<Vertex> GenerateBoundingBox(float aSize, const AML::vec3& aColor,
                                                   uint16_t aMaterial = 0);
    void Clear();

    std::vector<Vertex> GenerateTriangle(const AML::vec3& aP1, const AML::vec3& aP2,
                                                const AML::vec3& aP3, const AML::vec3& aColor,
                                                const AML::vec3& aNormal, uint16_t aMaterial);
    std::vector<Vertex> GenerateQuad(const AML::vec3& aP1, const AML::vec3& aP2,
                                            const AML::vec3& aP3, const AML::vec3& aP4,
                                            const AML::vec3& aColor, const AML::vec3& aNormal,
                                            uint16_t aMaterial);

    /*using MESH = RenderingPrimitive::PRIMITIVE;
    using Position = RenderingPrimitive::Position;
    using Normal = RenderingPrimitive::Normal;
    using Face = RenderingPrimitive::Face;
    using Color = RenderingPrimitive::Color;

    MeshManager(MESH aPrimitive) : mPrimitive(aPrimitive) {}




    //------------------------ start photon testing ------------------------
    void GeneratePhotons(uint32_t aCount);
    int32_t mPhotonOffset = -1;
    uint32_t mPhotonSize = 0;
    //------------------------  end  photon testing ------------------------

    RenderingPrimitive& GetPrimitives() {return mPrimitive;}
    const RenderingPrimitive& GetPrimitives() const {return mPrimitive;}
    uint32_t GetNumPrimitives() const {return mPhotonOffset >= 0 ? mPhotonOffset : mPrimitive.mFace.size();}
    bool DoesHavePhotons() const {return mPhotonSize > 0;}

    RenderingPrimitive mPrimitive;*/

    size_t GetMeshCount() const;
    Buffer* GetMeshBuffer(size_t aIndex) const;
    Mesh* GetMesh(size_t aIndex) const;

    Mesh* AddVertices(const std::vector<Vertex>& aVertices);

  private:
    struct MeshData
    {
        std::unique_ptr<Mesh> mMesh;
        UniquePtr<Buffer> mBuffer;
        MeshData(std::unique_ptr<Mesh>&& aMesh, UniquePtr<Buffer>&& aBuffer)
          : mMesh(std::move(aMesh)), mBuffer(std::move(aBuffer)) {}
    };

    std::vector<MeshData> mMeshes;

    //Buffer* mBuffer;
    //ModelLoader mModelLoader;

  private:
    DynamicRHI* mRhi;
};
