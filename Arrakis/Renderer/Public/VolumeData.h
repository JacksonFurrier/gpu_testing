#pragma once

#include <array>
#include <climits>
#include <cstdlib>
#include <functional>
#include <limits>
#include <vector>

#include "Core/Public/SharedPtr.h"
#include "Core/Public/UniquePtr.h"

#include "Renderer/Public/MaterialManager.h"
#include "Renderer/Public/ShaderTypes.h"
#include "Renderer/Public/VolumeConfig.h"

#define SPACE_PARTITIONING 2
#define SPACE_PARTITIONING_LEAF 4
#define MAX_CACHEENTRY_PER_AXIS 32

template <class T, class F>
T lerp(const T& a, const T& b, const F& f) {
    return (b - a) * f + a;
}

class VolumeData
{
  public:
    // using Density = double;
    class Voxel
    {
      public:
        struct VoxelData
        {
            uint32_t x;
            uint32_t y;
            friend bool operator==(const VoxelData& lhs, const VoxelData& rhs) noexcept;
        };
        // using VoxelData = AML::ivec2;
        using VoxelBaseValue = uint16_t;
        static constexpr uint8_t sBitCount = 16;
        static constexpr uint32_t sVoxelMaxValue = (1 << sBitCount) - 1;

        Voxel() noexcept;
        Voxel(const AML::vec4& rgba) noexcept;
        Voxel(VoxelBaseValue r, VoxelBaseValue g, VoxelBaseValue b, VoxelBaseValue a) noexcept;
        Voxel(float r, float g, float b, float a) noexcept;
        Voxel& operator=(const AML::vec4& rgba) noexcept;

        operator AML::vec4() const noexcept;
        explicit operator VoxelData() const noexcept;

        bool isBlack() const noexcept;
        friend bool operator==(const Voxel& lhs, const Voxel& rhs) noexcept;

      private:
        VoxelData mData;
    };

    class TransferFunction
    {
        float mDensityTolerance;

      public:
        std::map<float, MaterialHandle> mMaterials;
        TransferFunction(float aDensityTolerance) : mDensityTolerance(aDensityTolerance) {}
        TransferFunction(float aDensityTolerance, const std::map<float, MaterialHandle>& aMaterials)
          : mDensityTolerance(aDensityTolerance), mMaterials(aMaterials) {}
        Voxel Get(float aValue) const;
        bool IsUniform(const Voxel& v1, const Voxel& v2) const;
    };

    typedef int32_t VolumeIndex;

    struct SphericalHarmonics
    {
        AML::vec4 constant;  //TODO: use vec3
        AML::vec4 coefficients[9];
    };

    struct InnerNode_gpu
    {
        VolumeIndex nodes[SPACE_PARTITIONING * SPACE_PARTITIONING * SPACE_PARTITIONING];
    };

    struct LeafNode_gpu
    {
        static_assert(sizeof(Voxel::VoxelData) == 8);  //change on the shaderside as well
        Voxel::VoxelData
          data[SPACE_PARTITIONING_LEAF * SPACE_PARTITIONING_LEAF * SPACE_PARTITIONING_LEAF];
        //uint32_t material[SPACE_PARTITIONING_LEAF * SPACE_PARTITIONING_LEAF * SPACE_PARTITIONING_LEAF];
        //SphericalHarmonics lighting[8];
        AML::uvec4 lightingData;  //resolution.xyz; offset
        AML::vec4 position;       //(0,0,0) corner position; size
    };

  private:
    class Node
    {
      public:
        Node() {}
        virtual ~Node() {}
        virtual uint32_t VoxelCount() const = 0;
        virtual uint32_t Depth() const = 0;
        virtual uint32_t InnerCount() const = 0;
        virtual uint32_t LeafCount() const = 0;
        virtual void InitCache(uint32_t& aOffset) = 0;
        virtual uint32_t getLightDataCount() const = 0;
        virtual void ListLeaves(
          std::vector<std::pair<AML::uvec4, AML::vec4>>& aCacheData) const = 0;
        AML::vec4 position;  //(0,0,0) corner position; size
    };

    template <class Value, int SIZEX, int SIZEY = SIZEX, int SIZEZ = SIZEX>
    class LeafNode : public Node
    {
      public:
        static const int sSize = SIZEX * SIZEY * SIZEZ;
        static const int sSIZEX = SIZEX;
        static const int sSIZEY = SIZEY;
        static const int sSIZEZ = SIZEZ;
        bool uniform;
        AML::uvec4 mCacheData;
        Value mValues[sSize];
        Value& at(uint32_t x, uint32_t y, uint32_t z) {
            return mValues[x + y * SIZEX + z * SIZEX * SIZEY];
        }
        const Value& at(uint32_t x, uint32_t y, uint32_t z) const {
            return mValues[x + y * SIZEX + z * SIZEX * SIZEY];
        }
        uint32_t VoxelCount() const { return sSize; }
        uint32_t Depth() const { return 1; }
        uint32_t InnerCount() const { return 0; }
        uint32_t LeafCount() const { return 1; }
        void InitCache(uint32_t& aOffset) {
            mCacheData.w = aOffset;
            aOffset += mCacheData.x * mCacheData.y * mCacheData.z;
        }
        uint32_t getLightDataCount() const { return mCacheData.x * mCacheData.y * mCacheData.z; }
        void ListLeaves(std::vector<std::pair<AML::uvec4, AML::vec4>>& aCacheData) const {
            aCacheData.push_back(std::make_pair(mCacheData, position));
        }
    };
    template <class Value, int SIZEX, int SIZEY = SIZEX, int SIZEZ = SIZEX,
              class Leaf = LeafNode<Value, SIZEX, SIZEY, SIZEZ>>
    class InnerNode : public Node
    {
      public:
        static const int sSize = SIZEX * SIZEY * SIZEZ;
        static const int sSIZEX = SIZEX;
        static const int sSIZEY = SIZEY;
        static const int sSIZEZ = SIZEZ;
        UniquePtr<Node> mNodes[sSize];
        bool mLeaves[sSize];
        Material mMaterial;
        UniquePtr<Node>& at(uint32_t x, uint32_t y, uint32_t z) {
            return mNodes[x + y * SIZEX + z * SIZEX * SIZEY];
        }
        const UniquePtr<Node>& at(uint32_t x, uint32_t y, uint32_t z) const {
            return mNodes[x + y * SIZEX + z * SIZEX * SIZEY];
        }
        InnerNode() {
            for (uint32_t i = 0; i < sSize; ++i)
                mNodes[i] = nullptr;
        }
        uint32_t VoxelCount() const {
            uint32_t vRet = 0;
            for (uint32_t i = 0; i < sSize; ++i)
                if (mNodes[i] != nullptr)
                    vRet += mNodes[i]->VoxelCount();
            return vRet;
        }
        uint32_t Depth() const {
            uint32_t vRet = 0;
            for (uint32_t i = 0; i < sSize; ++i)
                if (mNodes[i] != nullptr)
                    vRet = std::max(vRet, mNodes[i]->Depth());
            return vRet + 1;
        }
        uint32_t InnerCount() const {
            uint32_t vRet = 0;
            for (uint32_t i = 0; i < sSize; ++i)
                if (mNodes[i] != nullptr)
                    vRet += mNodes[i]->InnerCount();
            return vRet + 1;
        }
        uint32_t LeafCount() const {
            uint32_t vRet = 0;
            for (uint32_t i = 0; i < sSize; ++i)
                if (mNodes[i] != nullptr)
                    vRet += mNodes[i]->LeafCount();
            return vRet;
        }
        void InitCache(uint32_t& aOffset) {
            for (uint32_t i = 0; i < sSize; ++i)
                if (mNodes[i] != nullptr)
                    mNodes[i]->InitCache(aOffset);
        }
        uint32_t getLightDataCount() const {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < sSize; ++i)
                if (mNodes[i] != nullptr)
                    sum += mNodes[i]->getLightDataCount();
            return sum;
        }
        void ListLeaves(std::vector<std::pair<AML::uvec4, AML::vec4>>& aCacheData) const {
            for (uint32_t i = 0; i < sSize; ++i)
                if (mNodes[i] != nullptr)
                    mNodes[i]->ListLeaves(aCacheData);
        }
    };

    AML::uvec3 mDim;
    AML::vec3 mVoxelSize = AML::vec3(1);
    std::vector<std::vector<std::vector<Voxel>>> mVolume;
    UniquePtr<Node> mParentNode;

    typedef LeafNode<Voxel, SPACE_PARTITIONING_LEAF> LeafNode_t;
    typedef InnerNode<Voxel, SPACE_PARTITIONING, SPACE_PARTITIONING, SPACE_PARTITIONING, LeafNode_t>
      InnerNode_t;

    constexpr std::array<uint32_t, 1024> getBunny() const;

    void ResizeVolume(const AML::uvec3& aDim);

    UniquePtr<Node> GenerateNTree(const TransferFunction& aTransfer, const AML::uvec3& aFrom,
                                  const AML::uvec3& aTo, float aMinDensity) const;
    VolumeIndex SerializeInnerNodes(Node* aNode, InnerNode_gpu* aInnerNodes,
                                    LeafNode_gpu* aLeafNodes, uint32_t& aInnerLocation,
                                    uint32_t& aLeafLocation) const;
    AML::uvec3 GetLightCacheResolution(const TransferFunction& aTransfer, const AML::uvec3& aFrom,
                                       const AML::uvec3& aTo) const;

  public:
    VolumeData() : mDim(AML::uvec3(1, 1, 1)), mVolume(), mParentNode(nullptr) {
        ResizeVolume(mDim);
    }
    VolumeData(const AML::uvec3& aDim) : mDim(aDim), mVolume(), mParentNode(nullptr) {
        ResizeVolume(mDim);
    }

    AML::uvec3 GetDimensions() const { return mDim; }
    void SetDimensions(const AML::uvec3& aDim);
    void LoadBunny();
    Voxel GetVoxel(const AML::uvec3& aPos) const;
    void SetVoxel(const Voxel aVoxel, const AML::uvec3& aPos);
    void LoadEmpty(const AML::uvec3& aDim);
    void LoadTest(const AML::uvec3& aDim);
    // void LoadFromFiles(const std::vector<std::string>& aFilenames);
    // void LoadFromFolder(const std::string& aFoldername, const std::string& aRegex);
    void Write(uint8_t* aInnerPtr, uint8_t* aLeafPtr) const;
    void GenerateNTree(const TransferFunction& aTransfer, float aMinDensity);
    void Export(const std::string& aFilename) const;
    void Import(const std::string& aFilename);

    void Save(const std::string aFilename) const;
    void Load(const std::string aFilename);

    void ExportDataStats(const std::string& aFilename, uint32_t aDensityCount,
                         uint32_t aGradientCount) const;

    void setVoxelSize(const AML::vec3& aSize) noexcept { mVoxelSize = aSize; }

    uint32_t getIGCount() const {
        assert(mParentNode != nullptr);
        return mParentNode->getLightDataCount();
    }
    size_t GetInnerBufferSize() const;
    size_t GetLeafBufferSize() const;
    uint32_t VoxelCount() const {
        if (mParentNode != nullptr)
            return mParentNode->VoxelCount();
        else
            return 0;
    }
    uint32_t VolumeDepth() const {
        if (mParentNode != nullptr)
            return mParentNode->Depth();
        else
            return 0;
    }
    uint32_t InnerCount() const {
        if (mParentNode != nullptr)
            return mParentNode->InnerCount();
        else
            return 0;
    }
    uint32_t LeafCount() const {
        if (mParentNode != nullptr)
            return mParentNode->LeafCount();
        else
            return 0;
    }
    void ListLeaves(std::vector<std::pair<AML::uvec4, AML::vec4>>& aCacheData) const {
        if (mParentNode != nullptr)
            mParentNode->ListLeaves(aCacheData);
    }

    void Rescale(const AML::uvec3& aDim);

    template <typename Functor>
    void Map(const Functor& aFunctor) {
        //could be done in threads
        for (uint32_t x = 0; x < mDim.x; ++x) {
            for (uint32_t y = 0; y < mDim.y; ++y) {
                for (uint32_t z = 0; z < mDim.z; ++z) {
                    mVolume[x][y][z] = aFunctor(mVolume[x][y][z]);
                }
            }
        }
    }

    template <typename Functor>
    void Map(const Functor& aFunctor) const {
        //could be done in threads
        for (uint32_t x = 0; x < mDim.x; ++x) {
            for (uint32_t y = 0; y < mDim.y; ++y) {
                for (uint32_t z = 0; z < mDim.z; ++z) {
                    aFunctor(mVolume[x][y][z]);
                }
            }
        }
    }

    template <typename Functor>
    void MapCoordinate(const Functor& aFunctor) {
        //could be done in threads
        for (uint32_t x = 0; x < mDim.x; ++x) {
            for (uint32_t y = 0; y < mDim.y; ++y) {
                for (uint32_t z = 0; z < mDim.z; ++z) {
                    mVolume[x][y][z] = aFunctor(mVolume[x][y][z], x, y, z);
                }
            }
        }
    }

    template <typename Functor>
    void MapCoordinate(const Functor& aFunctor) const {
        //could be done in threads
        for (uint32_t x = 0; x < mDim.x; ++x) {
            for (uint32_t y = 0; y < mDim.y; ++y) {
                for (uint32_t z = 0; z < mDim.z; ++z) {
                    aFunctor(mVolume[x][y][z], x, y, z);
                }
            }
        }
    }

    Voxel& at(uint32_t x, uint32_t y, uint32_t z) { return mVolume[x][y][z]; }
    const Voxel& at(uint32_t x, uint32_t y, uint32_t z) const { return mVolume[x][y][z]; }

    Voxel& at(float fx, float fy, float fz) {
        return at((uint32_t)(fx), (uint32_t)(fy), (uint32_t)(fz));
    }
    const Voxel& at(float fx, float fy, float fz) const {
        return at((uint32_t)(fx), (uint32_t)(fy), (uint32_t)(fz));
    }

    //Function: distance^2, current value, other value -> weight
    //It is executed an all values inside the rectangle of size 2*aSize+1 with the current point as origin
    void Filter(const std::function<float(float, Voxel, Voxel)>& aFunction,
                const AML::uvec3& aSize);

    void TransformBlackToTransparent();
};
