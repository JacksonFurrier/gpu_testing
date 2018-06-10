#pragma once

#include <vulkan/vulkan.h>
#include <vector>
#include <cstdlib>
#include <climits>
#include <limits>
#include "glm/glm.hpp"
#include "ArrakisMaterialManager.h"
#include "ArrakisVolumeConfig.h"

#define SPACE_PARTITIONING 2
#define SPACE_PARTITIONING_LEAF 4
#define MAX_CACHEENTRY_PER_AXIS 32

template <class T, class F>
T lerp(const T &a, const T &b, const F &f) {
    return (b-a)*f + a;
}

class ArrakisVolumeData {
public:
    typedef double Density;

    struct Voxel {
        float density;
        ArrakisMaterialHandle material;
        Voxel() {}
        Voxel(float density, ArrakisMaterialHandle material) : density(density), material(material) {}
    };

    class TransferFunction {
        float mDensityTolerance;
    public:
        std::map<float, ArrakisMaterialHandle> mMaterials;
        TransferFunction(float aDensityTolerance) : mDensityTolerance(aDensityTolerance) {}
        TransferFunction(float aDensityTolerance, const std::map<float, ArrakisMaterialHandle> &aMaterials) : mDensityTolerance(aDensityTolerance), mMaterials(aMaterials) {}
        Voxel  Get(float aValue) const;
        bool IsUniform(const Voxel &v1, const Voxel &v2) const;
    };

    typedef int32_t VolumeIndex;

    struct SphericalHarmonics {
        glm::vec4 constant;                  //TODO: use vec3
        glm::vec4 coefficients[9];
    };

    struct InnerNode_gpu {
	    VolumeIndex nodes[SPACE_PARTITIONING*SPACE_PARTITIONING*SPACE_PARTITIONING];
    };

    struct LeafNode_gpu {
        float density[SPACE_PARTITIONING_LEAF*SPACE_PARTITIONING_LEAF*SPACE_PARTITIONING_LEAF];
        uint32_t material[SPACE_PARTITIONING_LEAF*SPACE_PARTITIONING_LEAF*SPACE_PARTITIONING_LEAF];
        //SphericalHarmonics lighting[8];
        glm::uvec4 lightingData;        //resolution.xyz; offset
        glm::vec4 position;             //(0,0,0) corner position; size
    };

private:

    class Node {
    public:
        Node() {}
        virtual ~Node() {}
        virtual uint32_t VoxelCount() const = 0;
        virtual uint32_t Depth() const = 0;
        virtual uint32_t InnerCount() const = 0;
        virtual uint32_t LeafCount() const = 0;
        virtual void InitCache(uint32_t &aOffset) = 0;
        virtual uint32_t getLightDataCount() const = 0;
        virtual void ListLeaves(std::vector<std::pair<glm::uvec4, glm::vec4>> &aCacheData) const = 0;
        glm::vec4 position;             //(0,0,0) corner position; size
    };

    template <class Value, int SIZEX, int SIZEY = SIZEX, int SIZEZ = SIZEX>
    class LeafNode : public Node {
    public:
        static const int sSize = SIZEX*SIZEY*SIZEZ;
        static const int sSIZEX = SIZEX;
        static const int sSIZEY = SIZEY;
        static const int sSIZEZ = SIZEZ;
        bool uniform;
        glm::uvec4 mCacheData;
        Value mValues[sSize];
        Value &at(uint32_t x, uint32_t y, uint32_t z) {return mValues[x + y*SIZEX + z*SIZEX*SIZEY];}
        const Value &at(uint32_t x, uint32_t y, uint32_t z) const {return mValues[x + y*SIZEX + z*SIZEX*SIZEY];}
        uint32_t VoxelCount() const {return sSize;}
        uint32_t Depth() const {return 1;}
        uint32_t InnerCount() const {return 0;}
        uint32_t LeafCount() const {return 1;}
        void InitCache(uint32_t &aOffset) {
            mCacheData.w = aOffset;
            aOffset += mCacheData.x*mCacheData.y*mCacheData.z;
        }
        uint32_t getLightDataCount() const {return mCacheData.x*mCacheData.y*mCacheData.z;}
        void ListLeaves(std::vector<std::pair<glm::uvec4, glm::vec4>> &aCacheData) const {aCacheData.push_back(std::make_pair(mCacheData, position));}
    };
    template <class Value, int SIZEX, int SIZEY = SIZEX, int SIZEZ = SIZEX, class Leaf=LeafNode<Value,SIZEX,SIZEY,SIZEZ>>
    class InnerNode : public Node {
    public:
        static const int sSize = SIZEX*SIZEY*SIZEZ;
        static const int sSIZEX = SIZEX;
        static const int sSIZEY = SIZEY;
        static const int sSIZEZ = SIZEZ;
        Node *mNodes[sSize];
        bool mLeaves[sSize];
        ArrakisMaterial mMaterial;
        Node *&at(uint32_t x, uint32_t y, uint32_t z) {return mNodes[x + y*SIZEX + z*SIZEX*SIZEY];}
        const Node *&at(uint32_t x, uint32_t y, uint32_t z) const {return mNodes[x + y*SIZEX + z*SIZEX*SIZEY];}
        InnerNode() {for (uint32_t i = 0; i < sSize; ++i) mNodes[i] = nullptr;}
        ~InnerNode() {for (uint32_t i = 0; i < sSize; ++i) if (mNodes[i] != nullptr) delete mNodes[i];}
        uint32_t VoxelCount() const {
            uint32_t vRet = 0;
            for (uint32_t i = 0; i < sSize; ++i) if (mNodes[i] != nullptr) vRet += mNodes[i]->VoxelCount();
            return vRet;
        }
        uint32_t Depth() const {
            uint32_t vRet = 0;
            for (uint32_t i = 0; i < sSize; ++i) if (mNodes[i] != nullptr) vRet = std::max(vRet, mNodes[i]->Depth());
            return vRet+1;
        }
        uint32_t InnerCount() const {
            uint32_t vRet = 0;
            for (uint32_t i = 0; i < sSize; ++i) if (mNodes[i] != nullptr) vRet += mNodes[i]->InnerCount();
            return vRet + 1;
        }
        uint32_t LeafCount() const  {
            uint32_t vRet = 0;
            for (uint32_t i = 0; i < sSize; ++i) if (mNodes[i] != nullptr) vRet += mNodes[i]->LeafCount();
            return vRet;
        }
        void InitCache(uint32_t &aOffset) {
            for (uint32_t i = 0; i < sSize; ++i) if (mNodes[i] != nullptr) mNodes[i]->InitCache(aOffset);
        }
        uint32_t getLightDataCount() const {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < sSize; ++i) if (mNodes[i] != nullptr) sum += mNodes[i]->getLightDataCount();
            return sum;
        }
        void ListLeaves(std::vector<std::pair<glm::uvec4, glm::vec4>> &aCacheData) const {
            for (uint32_t i = 0; i < sSize; ++i) if (mNodes[i] != nullptr) mNodes[i]->ListLeaves(aCacheData);
        }
    };

    

    glm::uvec3 mDim;
    std::vector<std::vector<std::vector<Density> > > mVolume;
    Node *mParentNode;

    typedef LeafNode<Voxel, SPACE_PARTITIONING_LEAF> LeafNode_t;
    typedef InnerNode<Voxel, SPACE_PARTITIONING, SPACE_PARTITIONING, SPACE_PARTITIONING, LeafNode_t> InnerNode_t;
    
    const uint32_t PACKEDBUNNY[1024] = {0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,917504u,917504u,917504u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,1966080u,12531712u,16742400u,16742400u,16723968u,16711680u,8323072u,4128768u,2031616u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,6144u,2063360u,16776704u,33553920u,33553920u,33553920u,33553920u,33520640u,16711680u,8323072u,8323072u,2031616u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,268435456u,402653184u,134217728u,201326592u,67108864u,0u,0u,7168u,2031104u,16776960u,33554176u,33554176u,33554304u,33554176u,33554176u,33554176u,33553920u,16744448u,8323072u,4128768u,1572864u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,805306368u,939524096u,402653184u,478150656u,260046848u,260046848u,260046848u,125832192u,130055680u,67108608u,33554304u,33554304u,33554304u,33554304u,33554304u,33554304u,33554304u,33554176u,16776704u,8355840u,4128768u,917504u,0u,0u,0u,0u,0u,0u,0u,0u,0u,805306368u,1056964608u,1056964608u,528482304u,528482304u,260046848u,260046848u,260046848u,130039296u,130154240u,67108739u,67108807u,33554375u,33554375u,33554370u,33554368u,33554368u,33554304u,33554304u,16776960u,8330240u,4128768u,393216u,0u,0u,0u,0u,0u,0u,0u,0u,939524096u,1040187392u,1040187392u,520093696u,251658240u,251658240u,260046848u,125829120u,125829120u,130088704u,63045504u,33554375u,33554375u,33554375u,33554407u,33554407u,33554370u,33554370u,33554374u,33554310u,16776966u,4144642u,917504u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,15360u,130816u,262017u,4194247u,33554383u,67108847u,33554415u,33554407u,33554407u,33554375u,33554375u,33554318u,2031502u,32262u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,31744u,130816u,262019u,2097151u,134217727u,134217727u,67108863u,33554415u,33554407u,33554415u,33554383u,2097102u,982926u,32262u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,31744u,130816u,524263u,117964799u,127926271u,134217727u,67108863u,16777215u,4194303u,4194303u,2097151u,1048574u,65422u,16134u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,3u,31751u,130951u,524287u,252182527u,261095423u,261095423u,59768830u,2097150u,1048574u,1048575u,262143u,131070u,65534u,16134u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,7u,31751u,130959u,503840767u,520617982u,529530879u,261095423u,1048575u,1048574u,1048574u,524286u,524287u,131070u,65534u,16134u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,3u,1799u,32527u,134348750u,1040449534u,1057488894u,520617982u,51380223u,1048575u,1048575u,524287u,524287u,524287u,131070u,65534u,15886u,6u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,1536u,3968u,8175u,65535u,1006764030u,1040449534u,1057488894u,50855934u,524286u,524286u,524287u,524287u,524286u,262142u,131070u,65534u,32270u,14u,6u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,3968u,8160u,8191u,805371903u,2080505854u,2114191358u,101187582u,34078718u,524286u,524286u,524286u,524286u,524286u,524286u,262142u,131070u,32766u,8078u,3590u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,8128u,8176u,16383u,2013331455u,2080505854u,235143166u,101187582u,524286u,1048574u,1048574u,1048574u,1048574u,524286u,524286u,262142u,131070u,32766u,16382u,8070u,1024u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,8160u,8184u,1879064574u,2013331455u,470024190u,67371006u,524286u,1048574u,1048574u,1048574u,1048574u,1048574u,1048574u,524286u,524286u,262142u,65534u,16382u,8160u,1024u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,8128u,8184u,805322750u,402718719u,134479870u,524286u,524286u,1048574u,1048574u,1048574u,1048574u,1048574u,1048574u,1048574u,524286u,262142u,65534u,16382u,16368u,1792u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,3968u,8184u,16382u,131071u,262142u,524286u,1048574u,1048574u,1048574u,1048574u,1048574u,1048574u,1048574u,1048574u,524286u,262142u,65534u,16382u,16368u,1792u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,1792u,8184u,16380u,65535u,262143u,524286u,524286u,1048574u,1048574u,1048575u,1048574u,1048574u,1048574u,1048574u,524286u,262142u,65534u,16376u,16368u,1792u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,8176u,16376u,32767u,262143u,524286u,1048574u,1048574u,1048575u,1048575u,1048575u,1048575u,1048574u,1048574u,524286u,262142u,32766u,16376u,8176u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,4032u,8184u,32766u,262142u,524286u,524286u,1048575u,1048574u,1048574u,1048574u,1048574u,1048574u,1048574u,524286u,262142u,32766u,16376u,8176u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,384u,8184u,32766u,131070u,262142u,524286u,1048575u,1048574u,1048574u,1048574u,1048574u,1048574u,524286u,524286u,131070u,32766u,16368u,1920u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,4080u,32764u,65534u,262142u,524286u,524286u,524286u,1048574u,1048574u,524286u,524286u,524286u,262142u,131070u,32764u,8160u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,256u,16376u,32760u,131068u,262140u,262142u,524286u,524286u,524286u,524286u,524286u,262142u,131070u,65532u,16368u,3840u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,3968u,32752u,65528u,131068u,262142u,262142u,262142u,262142u,262142u,262142u,262140u,131064u,32752u,7936u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,8064u,32736u,65528u,131070u,131070u,131070u,131070u,131070u,131070u,65532u,32752u,8160u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,3456u,16376u,32764u,65534u,65534u,65534u,32766u,32764u,16380u,4048u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,48u,2680u,8188u,8188u,8188u,8188u,4092u,120u,16u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,120u,248u,508u,508u,508u,248u,240u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,96u,240u,504u,504u,504u,240u,96u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,224u,224u,224u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u};

    void ResizeVolume(const glm::uvec3 &aDim);

    Node* GenerateNTree(const TransferFunction &aTransfer, const glm::vec3 &aFrom, const glm::vec3 &aTo, float aMinDensity) const;
    VolumeIndex SerialzeInnerNodes(Node *aNode, InnerNode_gpu *aInnerNodes, LeafNode_gpu *aLeafNodes, uint32_t &aInnerLocation, uint32_t &aLeafLocation) const;
    glm::uvec3 GetLightCacheResolution(const TransferFunction &aTransfer, const glm::vec3 &aFrom, const glm::vec3 &aTo) const;

public:


    ArrakisVolumeData() : mDim(glm::uvec3(1,1,1)), mVolume(), mParentNode(nullptr) {ResizeVolume(mDim);}
    ArrakisVolumeData(const glm::uvec3 &aDim) : mDim(aDim), mVolume(), mParentNode(nullptr) {ResizeVolume(mDim);}
    ~ArrakisVolumeData() {if (mParentNode != nullptr) delete mParentNode;}

    glm::uvec3 GetDimensions() const {return mDim;}
    void SetDimensions(const glm::uvec3 &aDim);
    void LoadBunny();
    void SetVoxel(const Density &aDensity, const glm::uvec3 &aPos) {mVolume[aPos.x][aPos.y][aPos.z] = aDensity;}
    void LoadEmpty(const glm::uvec3 &aDim);
    void LoadTest(const glm::uvec3 &aDim);
    void LoadFromFiles(const std::vector<std::string> &aFilenames);
    void LoadFromFile(const std::string &aFoldername, const std::string &aFilename);
    void LoadFromFolder(const std::string &aFoldername);
    void LoadFromRawFile(const std::string &aFilename, uint32_t aWidth, uint32_t aHeight, uint32_t aDepth, uint32_t aBits);
    void Write(uint8_t *aInnerPtr, uint8_t *aLeafPtr) const;
    void GenerateNTree(const TransferFunction &aTransfer, float aMinDensity);
    void Load(const ArrakisVolueConfig &aConfig, const std::string &aName);
    uint32_t getIGCount() const {assert(mParentNode != nullptr); return mParentNode->getLightDataCount();}
    VkDeviceSize GetInnerBufferSize() const;
    VkDeviceSize GetLeafBufferSize() const;
    uint32_t VoxelCount() const {if (mParentNode != nullptr) return mParentNode->VoxelCount(); else return 0;}
    uint32_t VolumeDepth() const {if (mParentNode != nullptr) return mParentNode->Depth(); else return 0;}
    uint32_t InnerCount() const {if (mParentNode != nullptr) return mParentNode->InnerCount(); else return 0;}
    uint32_t LeafCount() const {if (mParentNode != nullptr) return mParentNode->LeafCount(); else return 0;}
    void ListLeaves(std::vector<std::pair<glm::uvec4, glm::vec4>> &aCacheData) const {if (mParentNode != nullptr) mParentNode->ListLeaves(aCacheData);}

    void Rescale(const glm::uvec3 &aDim);

    void Save(const std::string aFilename) const;
    void Load(const std::string aFilename);

    template <typename Functor>
    void Map(Functor aFunctor)
    {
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
    void MapCoordinate(Functor aFunctor)
    {
        //could be done in threads
        for (uint32_t x = 0; x < mDim.x; ++x) {
            for (uint32_t y = 0; y < mDim.y; ++y) {
                for (uint32_t z = 0; z < mDim.z; ++z) {
                    mVolume[x][y][z] = aFunctor(mVolume[x][y][z], x, y, z);
                }
            }
        }
    }

    Density &at(uint32_t x, uint32_t y, uint32_t z) {return mVolume[x][y][z];}
    const Density &at(uint32_t x, uint32_t y, uint32_t z) const {return mVolume[x][y][z];}


    Density &at(float fx, float fy, float fz) {return at((uint32_t)(fx), (uint32_t)(fy), (uint32_t)(fz));}
    const Density &at(float fx, float fy, float fz) const {return at((uint32_t)(fx), (uint32_t)(fy), (uint32_t)(fz));}

};