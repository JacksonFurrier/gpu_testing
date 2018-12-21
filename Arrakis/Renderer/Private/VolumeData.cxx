#include "Renderer/Public/VolumeData.h"

#define _USE_MATH_DEFINES
#include <algorithm>
#include <cmath>
#include <fstream>
#include <istream>
#include <regex>
#include <set>
#include <sstream>
#include <string>
#include <thread>

#ifndef ARRAKIS_MACOS
#    include <experimental/filesystem>

namespace fs = std::experimental::filesystem;
#endif

// #include "dcmtk/config/osconfig.h" /* make sure OS specific configuration is included first */
// #include "dcmtk/dcmdata/dcpxitem.h"
// #include "dcmtk/dcmdata/dctk.h"
// #include "dcmtk/dcmimgle/dcmimage.h"

#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image.h"
#include "stb_image_write.h"

// #include "SDL.h"
// #include "SDL_image.h"

#ifdef max
#    undef max
#endif

#ifdef min
#    undef min
#endif

#include "Core/Public/FileIO/VolumeReader.h"
#include "Renderer/Public/ShaderTypes.h"

#ifndef M_PI
#    define M_PI 3.14159265358979323846
#endif

//TODO this should be an input
const uint32_t gMaxNumThreads = 32;

void VolumeData::ResizeVolume(const AML::uvec3& aDim) {
    //std::vector::resize keeps the original values with index lower than the new size
    mVolume.resize(aDim.x);
    for (uint32_t i = 0; i < aDim.x; ++i) {
        mVolume[i].resize(aDim.y);
        for (uint32_t j = 0; j < aDim.y; ++j) {
            mVolume[i][j].resize(aDim.z);
        }
    }
}

void VolumeData::LoadTest(const AML::uvec3& aDim) {
    SetDimensions(aDim);
    for (uint32_t i = 0; i < mDim.x; ++i) {
        for (uint32_t j = 0; j < mDim.y; ++j) {
            for (uint32_t k = 0; k < mDim.z; ++k) {
                AML::vec3 vPos((float)i / mDim.x, (float)j / mDim.x, (float)k / mDim.x);
                vPos *= M_PI;
                mVolume[i][j][k] =
                  AML::vec4(1, 1, 1, sin(vPos.x) * sin(vPos.y) * sin(vPos.z) > 0.5 ? 1 : 0);
            }
        }
    }
}

void VolumeData::LoadBunny() {
    SetDimensions(AML::uvec3(32, 32, 32));
    auto bunny = getBunny();
    for (uint32_t i = 0; i < mDim.x; ++i) {
        for (uint32_t j = 0; j < mDim.y; ++j) {
            for (uint32_t k = 0; k < mDim.z; ++k) {
                mVolume[i][j][k] = AML::vec4(1, 1, 1, (bunny[i * 32 + k] & (1 << j) ? 1.0f : 0.0f));
            }
        }
    }
}

void VolumeData::LoadEmpty(const AML::uvec3& aDim) {
    SetDimensions(aDim);
    for (uint32_t i = 0; i < mDim.x; ++i) {
        for (uint32_t j = 0; j < mDim.y; ++j) {
            for (uint32_t k = 0; k < mDim.z; ++k) {
                mVolume[i][j][k] = AML::vec4(0);
            }
        }
    }
}

// void VolumeData::LoadFromFolder(const std::string& aFoldername, const std::string& aRegex) {
// #ifndef ARRAKIS_MACOS
//     std::vector<std::string> vFilenames;
//     std::regex vRegex(aRegex);
//     for (auto& p : fs::directory_iterator(aFoldername)) {
//         if (fs::is_directory(p))
//             continue;
//         std::stringstream vStringStream;
//         vStringStream << p;
//         std::string vFilename = std::string(vStringStream.str());
//         if (!std::regex_match(vFilename, vRegex))
//             continue;
//         vFilenames.push_back(vFilename);
//     }
//     std::sort(std::begin(vFilenames), std::end(vFilenames),
//               [](const std::string& lhs, const std::string& rhs) {
//                   if (lhs.length() != rhs.length())
//                       return lhs.length() < rhs.length();
//                   return lhs < rhs;
//               });
//     LoadFromFiles(vFilenames);
// #else
//     throw "Usupported";
// #endif
// }

// //http://sdl.beuc.net/sdl.wiki/Pixel_Access
// Uint32 getpixel(SDL_Surface* surface, int x, int y) {
//     int bpp = surface->format->BytesPerPixel;
//     /* Here p is the address to the pixel we want to retrieve */
//     Uint8* p = (Uint8*)surface->pixels + y * surface->pitch + x * bpp;

//     switch (bpp) {
//         case 1:
//             return *p;
//             break;

//         case 2:
//             return *(Uint16*)p;
//             break;

//         case 3:
//             if (SDL_BYTEORDER == SDL_BIG_ENDIAN)
//                 return p[0] << 16 | p[1] << 8 | p[2];
//             else
//                 return p[0] | p[1] << 8 | p[2] << 16;
//             break;

//         case 4:
//             return *(Uint32*)p;
//             break;

//         default:
//             return 0; /* shouldn't happen, but avoids warnings */
//     }
// }

// void VolumeData::LoadFromFiles(const std::vector<std::string>& aFilenames) {
//     const auto setSize = [&, this](uint32_t z, uint32_t aWidth, uint32_t aHeight) {
//         if (z == 0) {
//             SetDimensions(AML::uvec3(aWidth, aFilenames.size(), aHeight));
//             std::cout << "Volume size: " << aWidth << "x" << aFilenames.size() << "x" << aHeight
//                       << std::endl;
//         }
//         else {
//             assert(mDim.x == aWidth && mDim.z == aHeight);
//         }
//     };
//     auto v8bitconverter = [](const void* aPixelData, uint32_t aIndex) {
//         return static_cast<float>(reinterpret_cast<const uint32_t*>(aPixelData)[aIndex]) / 256.f;
//     };
//     auto v16bitconverter = [](const void* aPixelData, uint32_t aIndex) {
//         return static_cast<float>(reinterpret_cast<const uint32_t*>(aPixelData)[aIndex]) / 65536.f;
//     };
//     std::regex vTifRegex(".*.tif");
//     for (uint32_t z = 0; z < aFilenames.size(); ++z) {
//         std::cout << "Loading file: " << aFilenames[z] << std::endl;
//         uint32_t vHeight = 0;
//         uint32_t vWidth = 0;
//         uint32_t bitCount = aBitcount;
//         double vMin, vMax;
//         vMin = vMax = 0;
//         void* pixelData;
//         auto read = [vWidth, vHeight, z, this, &vMin, &vMax](auto aConverter,
//                                                              const auto& aPixelData) {
//             for (uint32_t x = 0; x < vWidth; ++x) {
//                 for (uint32_t y = 0; y < vHeight; ++y) {
//                     //TODO transfer function should be applied here
//                     mVolume[x][mDim.y - z - 1][y] =
//                       AML::vec4(1, 1, 1,
//                                 lerp(static_cast<float>(vMin), static_cast<float>(vMax),
//                                      aConverter(aPixelData, y * vWidth + x))
//                                   / vMax);
//                     //static_cast<float>(pixelData[y * vWidth + x]) / 256.f;
//                 }
//             }
//         };
//         if (std::regex_match(aFilenames[z], vTifRegex)) {
//             auto deleter = [](SDL_Surface* vsurface) { SDL_FreeSurface(vsurface); };
//             std::unique_ptr<SDL_Surface, decltype(deleter)> vSurface(
//               IMG_Load(aFilenames[z].c_str()), deleter);

//             if (vSurface == nullptr) {
//                 printf("IMG_Load failed: %s\n", SDL_GetError());
//             }
//             assert(vSurface != nullptr);
//             vHeight = vSurface->h;
//             vWidth = vSurface->w;
//             vMax = 100;
//             setSize(z, vWidth, vHeight);
//             for (uint32_t x = 0; x < vWidth; ++x) {
//                 for (uint32_t y = 0; y < vHeight; ++y) {
//                     Uint32 p = getpixel(vSurface.get(), x, y);
//                     Uint8 r, g, b, a;
//                     SDL_GetRGBA(p, vSurface->format, &r, &g, &b, &a);
//                     //TODO do we need to recalculate the opacity for all files?
//                     uint32_t s = r;
//                     s += g;
//                     s += b;
//                     s /= 3;
//                     a = static_cast<uint8_t>(s);
//                     mVolume[x][mDim.y - z - 1][y] = Voxel(r, g, b, a);
//                 }
//             }
//         }
//         else {  //needs dcmtk
//             assert(aBitcount == 8 || aBitcount == 16);
//             assert(false);
//             // this is not tested since stb loader is added
//             //     DicomImage vImage(aFilenames[z].c_str());
//             //     EI_Status vResult = vImage.getStatus();
//             //     assert(vResult == EIS_Normal);
//             //     if (!vImage.isMonochrome()) assert(false);
//             //         vImage.setMinMaxWindow();
//             //         uint32_t vHeight = vImage.getHeight();
//             //         uint32_t vWidth = vImage.getWidth();
//             // setSize(z, vWidth, vHeight);
//             //         auto pixelData = vImage.getOutputData(aBitcount);
//             //         assert(pixelData != NULL);
//             // vImage.getMinMaxValues(vMin, vMax);
//             if (bitCount == 8)
//                 read(v8bitconverter, pixelData);
//             else if (bitCount == 16)
//                 read(v16bitconverter, pixelData);
//             else
//                 assert(false);
//         }
//     }
//     // assert(false);
// }

VolumeData::VolumeIndex VolumeData::SerializeInnerNodes(Node* aNode, InnerNode_gpu* aInnerNodes,
                                                        LeafNode_gpu* aLeafNodes,
                                                        uint32_t& aInnerLocation,
                                                        uint32_t& aLeafLocation) const {
    if (aNode == nullptr) {  //empty
        return 0;
    }
    LeafNode_t* vLeaf = dynamic_cast<LeafNode_t*>(aNode);
    if (vLeaf != nullptr) {  //leaf
        LeafNode_gpu* l = &aLeafNodes[aLeafLocation];
        l->position = AML::vec4(aNode->position);
        //std::cout<<l->position.w<<std::endl;
        l->lightingData = vLeaf->mCacheData;
        VolumeIndex vRet = -(
          ++aLeafLocation);  //aLeafLocation is already incremented -> 0 = nullptr, indexing starts at -1 and is decreasing (for leaves)
        for (uint32_t x = 0; x < LeafNode_t::sSIZEX; ++x) {
            for (uint32_t y = 0; y < LeafNode_t::sSIZEY; ++y) {
                for (uint32_t z = 0; z < LeafNode_t::sSIZEZ; ++z) {
                    Voxel v = vLeaf->at(x, y, z);
                    l->data[x + y * LeafNode_t::sSIZEX
                            + z * LeafNode_t::sSIZEX * LeafNode_t::sSIZEY] =
                      static_cast<Voxel::VoxelData>(v);
                    // l->material[x + y * LeafNode_t::sSIZEX
                    //             + z * LeafNode_t::sSIZEX * LeafNode_t::sSIZEY] = v.material;
                }
            }
        }
        return vRet;
    }
    else {  //inner node
        InnerNode_t* vInnerNode = dynamic_cast<InnerNode_t*>(aNode);
        assert(vInnerNode != nullptr);
        InnerNode_gpu& l = aInnerNodes[aInnerLocation++];
        VolumeIndex vRet =
          aInnerLocation;  //aInnerLocation is already incremented -> 0 = nullptr, indexing starts at 1 and is increasing (for inner nodes)
        for (uint32_t x = 0; x < InnerNode_t::sSIZEX; ++x) {
            for (uint32_t y = 0; y < InnerNode_t::sSIZEY; ++y) {
                for (uint32_t z = 0; z < InnerNode_t::sSIZEZ; ++z) {
                    l.nodes[x + y * InnerNode_t::sSIZEX
                            + z * InnerNode_t::sSIZEX * InnerNode_t::sSIZEY] =
                      SerializeInnerNodes(vInnerNode->at(x, y, z).get(), aInnerNodes, aLeafNodes,
                                          aInnerLocation, aLeafLocation);
                }
            }
        }
        return vRet;
    }
}

void VolumeData::Write(uint8_t* aInnerPtr, uint8_t* aLeafPtr) const {
    AML::ivec4* vDim = reinterpret_cast<AML::ivec4*>(aInnerPtr);
    AML::vec4& vSize =
      *reinterpret_cast<AML::vec4*>(aInnerPtr + sizeof(AML::ivec4) / sizeof(uint8_t));
    AML::vec4& vContentSize = *reinterpret_cast<AML::vec4*>(aInnerPtr + sizeof(AML::ivec4)
                                                            + sizeof(AML::vec4) / sizeof(uint8_t));
    InnerNode_gpu* vBuffer =
      reinterpret_cast<InnerNode_gpu*>(aInnerPtr + (sizeof(AML::ivec4) / sizeof(uint8_t))
                                       + 2 * (sizeof(AML::vec4) / sizeof(uint8_t)));
    LeafNode_gpu* vLeafBuffer = reinterpret_cast<LeafNode_gpu*>(aLeafPtr);
    uint32_t p1, p2;
    p1 = p2 = 0;
    VolumeIndex vStartingIndex =
      SerializeInnerNodes(mParentNode.get(), vBuffer, vLeafBuffer, p1, p2);

    const AML::uvec3 vInnerSize(InnerNode_t::sSIZEX, InnerNode_t::sSIZEY, InnerNode_t::sSIZEZ);
    const AML::uvec3 vLeafSize(LeafNode_t::sSIZEX, LeafNode_t::sSIZEY, LeafNode_t::sSIZEZ);
    AML::uvec3 vVolumeSize = vLeafSize;
    while (vVolumeSize.x * vInnerSize.x <= mDim.x || vVolumeSize.y * vInnerSize.y <= mDim.y
           || vVolumeSize.z * vInnerSize.z <= mDim.z)
        vVolumeSize *= vInnerSize;

    (*vDim) = AML::ivec4(vVolumeSize.x, vVolumeSize.y, vVolumeSize.z, vStartingIndex);
    vContentSize =
      AML::vec4(mDim.x, mDim.y, mDim.z, 1) * AML::vec4(mVoxelSize.x, mVoxelSize.y, mVoxelSize.z, 1);
    vSize = AML::vec4(vVolumeSize.x, vVolumeSize.y, vVolumeSize.z, 1)
            * AML::vec4(mVoxelSize.x, mVoxelSize.y, mVoxelSize.z, 1);
    const float vMaxSize = std::max(vContentSize.x, std::max(vContentSize.y, vContentSize.z));
    vContentSize /= vMaxSize;
    vSize /= vMaxSize;
    /*float *vData = reinterpret_cast<float*>(aPtr + (sizeof(AML::uvec4) + sizeof(AML::uvec4)) / sizeof(uint8_t));
    for (uint32_t x = 0; x < mDim.x; ++x) {
        for (uint32_t y = 0; y < mDim.y; ++y) {
            for (uint32_t z = 0; z < mDim.z; ++z) {
                uint32_t vCoord = z*mDim.y*mDim.x + mDim.x*y + x;
                vData[vCoord] = mVolume[x][y][z];
            }
        }
    }*/
}

void VolumeData::SetDimensions(const AML::uvec3& aDim) {
    mDim = aDim;
    ResizeVolume(mDim);
}

/*VkDeviceSize VolumeData::GetBufferSize() const
{
    return sizeof(AML::uvec4) + sizeof(AML::vec4) + mDim.x*mDim.y*mDim.z*sizeof(float);
}*/

size_t VolumeData::GetInnerBufferSize() const {
    return sizeof(AML::uvec4) + 2 * sizeof(AML::vec4) + InnerCount() * sizeof(InnerNode_gpu);
}

size_t VolumeData::GetLeafBufferSize() const {
    return LeafCount() * sizeof(LeafNode_gpu);
}

void VolumeData::Rescale(const AML::uvec3& aDim) {
    const auto vVolume = mVolume;
    ResizeVolume(aDim);
    AML::vec3 vRate(mDim.x, mDim.y, mDim.z);
    vRate /= aDim;
    for (uint32_t x = 0; x < aDim.x; ++x) {
        for (uint32_t y = 0; y < aDim.y; ++y) {
            for (uint32_t z = 0; z < aDim.z; ++z) {
                AML::uvec3 vMinPos((float)x * vRate.x, (float)y * vRate.y, (float)z * vRate.z);
                AML::uvec3 vMaxPos((float)(x + 1) * vRate.x - 1, (float)(y + 1) * vRate.y - 1,
                                   (float)(z + 1) * vRate.z - 1);
                vMaxPos = AML::vec3(std::max(vMaxPos.x, vMinPos.x), std::max(vMaxPos.y, vMinPos.y),
                                    std::max(vMaxPos.z, vMinPos.z));
                mVolume[x][y][z] = 0;
                for (uint32_t x2 = vMinPos.x; x2 <= vMaxPos.x; ++x2) {
                    for (uint32_t y2 = vMinPos.y; y2 <= vMaxPos.y; ++y2) {
                        for (uint32_t z2 = vMinPos.z; z2 <= vMaxPos.z; ++z2) {
                            mVolume[x][y][z] = static_cast<AML::vec4>(mVolume[x][y][z])
                                               + static_cast<AML::vec4>(vVolume[x2][y2][z2]);
                        }
                    }
                }
                AML::uvec3 vSize = AML::uvec3(1) + vMaxPos - vMinPos;
                mVolume[x][y][z] = static_cast<AML::vec4>(mVolume[x][y][z])
                                   / (float)(vSize.x * vSize.y * vSize.z);  //use the average
            }
        }
    }
    mDim = aDim;
}

void VolumeData::Save(const std::string aFilename) const {
    std::ofstream vOut(aFilename.c_str(), std::ios::binary);
    assert(vOut.is_open());
    vOut.write(reinterpret_cast<char const*>(&mDim.x), sizeof(mDim.x));
    vOut.write(reinterpret_cast<char const*>(&mDim.y), sizeof(mDim.y));
    vOut.write(reinterpret_cast<char const*>(&mDim.z), sizeof(mDim.z));
    for (uint32_t x = 0; x < mDim.x; ++x) {
        for (uint32_t y = 0; y < mDim.y; ++y) {
            for (uint32_t z = 0; z < mDim.z; ++z) {
                vOut.write(reinterpret_cast<char const*>(&mVolume[x][y][z]),
                           sizeof(mVolume[x][y][z]));
            }
        }
    }
    vOut.close();
}

void VolumeData::Load(const std::string aFilename) {
    std::ifstream vIn(aFilename.c_str(), std::ios::binary);
    assert(vIn.is_open());
    AML::uvec3 vDim;
    vIn.read(reinterpret_cast<char*>(&vDim.x), sizeof(vDim.x));
    vIn.read(reinterpret_cast<char*>(&vDim.y), sizeof(vDim.y));
    vIn.read(reinterpret_cast<char*>(&vDim.z), sizeof(vDim.z));
    SetDimensions(vDim);  //sets mDim
    for (uint32_t x = 0; x < mDim.x; ++x) {
        for (uint32_t y = 0; y < mDim.y; ++y) {
            for (uint32_t z = 0; z < mDim.z; ++z) {
                vIn.read(reinterpret_cast<char*>(&mVolume[x][y][z]), sizeof(mVolume[x][y][z]));
            }
        }
    }
    vIn.close();
}

VolumeData::Voxel VolumeData::TransferFunction::Get(float aValue) const {
    Voxel vRet(AML::vec4(1, 1, 1, aValue));
    return vRet;
}

bool operator==(const VolumeData::Voxel::VoxelData& lhs,
                const VolumeData::Voxel::VoxelData& rhs) noexcept {
    return lhs.x == rhs.x && lhs.y == rhs.y;
}

bool operator==(const VolumeData::Voxel& lhs, const VolumeData::Voxel& rhs) noexcept {
    return lhs.mData == rhs.mData;
}

bool VolumeData::TransferFunction::IsUniform(const VolumeData::Voxel& v1,
                                             const VolumeData::Voxel& v2) const {
    return v1 == v2;
}

void VolumeData::GenerateNTree(const TransferFunction& aTransfer, float aMinDensity) {
    mParentNode =
      GenerateNTree(aTransfer, AML::uvec3(0, 0, 0), AML::uvec3(GetDimensions()), aMinDensity);
    uint32_t vOffset = 0;
    if (mParentNode != nullptr) {
        mParentNode->InitCache(vOffset);
    }
    else {
        std::cout << "The volume is empty" << std::endl;
        //TODO create an empty volume
    }
}

AML::uvec3 VolumeData::GetLightCacheResolution(const TransferFunction& aTransfer,
                                               const AML::uvec3& aFrom,
                                               const AML::uvec3& aTo) const {
    return AML::uvec3((aTo - aFrom) * MAX_CACHEENTRY_PER_AXIS / GetDimensions());
}

UniquePtr<VolumeData::Node> VolumeData::GenerateNTree(const TransferFunction& aTransfer,
                                                      const AML::uvec3& aFrom,
                                                      const AML::uvec3& aTo,
                                                      float aMinDensity) const  //ugly, but simple
{
    if (aFrom.x >= aTo.x || aFrom.y >= aTo.y || aFrom.z >= aTo.z || aFrom.x >= mDim.x
        || aFrom.y >= mDim.y || aFrom.z >= mDim.z)
        return nullptr;
    //TODO this should be handled in a job manager
    static uint32_t sNumThreads = 0;
    auto v = AML::vec3(aFrom) / AML::vec3(GetDimensions());
    AML::vec4 vPosition(v.x, v.y, v.z, (aTo.x - aFrom.x) / GetDimensions().x);
    // AML::uvec4 vPosition(aFrom);
    //std::cout<<vPosition.x<<" "<<vPosition.y<<" "<<vPosition.z<<" "<<vPosition.w<<std::endl;
    //AML::vec4 vPosition(0.5f);
    if (static_cast<uint32_t>(aTo.x - aFrom.x) <= LeafNode_t::sSIZEX
        && static_cast<uint32_t>(aTo.y - aFrom.y) <= LeafNode_t::sSIZEY
        && static_cast<uint32_t>(aTo.z - aFrom.z) <= LeafNode_t::sSIZEZ) {  //leaf
        UniquePtr<LeafNode_t> vLeaf = makeUnique<LeafNode_t>();
        vLeaf->uniform = true;
        vLeaf->position = vPosition;
        auto vRes = GetLightCacheResolution(aTransfer, aFrom, aTo);
        vLeaf->mCacheData = AML::uvec4(vRes.x, vRes.y, vRes.z, 0);
        //std::cout<<vLeaf->mCacheData.x<<" "<<vLeaf->mCacheData.y<<" "<<vLeaf->mCacheData.z<<std::endl;
        bool empty = true;
        for (uint32_t ix = 0; ix < LeafNode_t::sSIZEX; ++ix) {
            for (uint32_t iy = 0; iy < LeafNode_t::sSIZEY; ++iy) {
                for (uint32_t iz = 0; iz < LeafNode_t::sSIZEZ; ++iz) {
                    Voxel f;
                    if (ix < aTo.x - aFrom.x && iy < aTo.y - aFrom.y && iz < aTo.z - aFrom.z
                        && ix + aFrom.x < mDim.x && iy + aFrom.y < mDim.y
                        && iz + aFrom.z < mDim.z) {
                        f = at(aFrom.x + ix, aFrom.y + iy, aFrom.z + iz);
                    }
                    // Density f = at(lerp(aFrom.x, aTo.x, ((float)(ix) + 0.5f) / LeafNode_t::sSIZEX),
                    //                lerp(aFrom.y, aTo.y, ((float)(iy) + 0.5f) / LeafNode_t::sSIZEY),
                    //                lerp(aFrom.z, aTo.z, ((float)(iz) + 0.5f) / LeafNode_t::sSIZEZ));
                    vLeaf->at(ix, iy, iz) = f;  //aTransfer.Get(f);
                    //vLeaf->at(ix, iy, iz).material = (ix+iy+iz) % 2 == 0 ? 0 : 1;
                    if (!aTransfer.IsUniform(vLeaf->at(ix, iy, iz), vLeaf->at(0, 0, 0)))
                        vLeaf->uniform = false;
                    //if (vLeaf->at(ix, iy, iz).material != MaterialManager::EmptyMaterial) empty = false;
                    if (const auto v = static_cast<Voxel::VoxelData>(f); v.x != 0 || v.y != 0)
                        empty = false;
                }
            }
        }
        if (empty)
            return nullptr;
        else
            return vLeaf;
    }
    else {  //inner node
        UniquePtr<InnerNode_t> vNode = makeUnique<InnerNode_t>();
        vNode->position = vPosition;
        bool empty = true;
        bool uniform = true;
        const AML::uvec3 vInnerSize(InnerNode_t::sSIZEX, InnerNode_t::sSIZEY, InnerNode_t::sSIZEZ);
        const AML::uvec3 vLeafSize(LeafNode_t::sSIZEX, LeafNode_t::sSIZEY, LeafNode_t::sSIZEZ);
        AML::uvec3 vSize = vLeafSize;
        while (vSize.x * vInnerSize.x < static_cast<uint32_t>(aTo.x - aFrom.x)
               || vSize.y * vInnerSize.y < static_cast<uint32_t>(aTo.y - aFrom.y)
               || vSize.z * vInnerSize.z < static_cast<uint32_t>(aTo.z - aFrom.z))
            vSize *= vInnerSize;
        const auto vCore = [&, this](uint32_t ix, uint32_t iy, uint32_t iz) {
            UniquePtr<Node> vChild =
              GenerateNTree(aTransfer, aFrom + AML::uvec3(ix, iy, iz) * vSize,
                            aFrom + AML::uvec3(ix + 1, iy + 1, iz + 1) * vSize, aMinDensity);
            if (vChild != nullptr) {
                empty = false;
                if (uniform) {
                    LeafNode_t* vLeaf = dynamic_cast<LeafNode_t*>(vChild.get());
                    LeafNode_t* vFirst = dynamic_cast<LeafNode_t*>(vNode->at(0, 0, 0).get());
                    if (vLeaf == nullptr || vFirst == nullptr || !vLeaf->uniform || !vFirst->uniform
                        || !aTransfer.IsUniform(vLeaf->at(0, 0, 0), vFirst->at(0, 0, 0))) {
                        uniform = false;
                    }
                }
            }
            vNode->at(ix, iy, iz) = std::move(vChild);
        };
        std::vector<std::thread> vThreads;
        for (uint32_t ix = 0; ix < InnerNode_t::sSIZEX; ++ix) {
            for (uint32_t iy = 0; iy < InnerNode_t::sSIZEY; ++iy) {
                for (uint32_t iz = 0; iz < InnerNode_t::sSIZEZ; ++iz) {
                    if (sNumThreads < gMaxNumThreads) {
                        vThreads.emplace_back(vCore, ix, iy, iz);
                        sNumThreads++;
                    }
                    else
                        vCore(ix, iy, iz);
                }
            }
        }
        for (auto& itr : vThreads) {
            sNumThreads--;
            itr.join();
        }
        if (empty) {
            return nullptr;
        }
        else {
            if (uniform) {
                UniquePtr<LeafNode_t> vLeaf = makeUnique<LeafNode_t>();
                vLeaf->uniform = true;
                vLeaf->position = vPosition;
                for (uint32_t ix = 0; ix < LeafNode_t::sSIZEX; ++ix) {
                    for (uint32_t iy = 0; iy < LeafNode_t::sSIZEY; ++iy) {
                        for (uint32_t iz = 0; iz < LeafNode_t::sSIZEZ; ++iz) {
                            vLeaf->at(ix, iy, iz) =
                              static_cast<LeafNode_t*>(vNode->at(ix, iy, iz).get())->at(0, 0, 0);
                            if (!aTransfer.IsUniform(vLeaf->at(ix, iy, iz), vLeaf->at(0, 0, 0)))
                                vLeaf->uniform = false;
                        }
                    }
                }
                return vLeaf;
            }
            else {
                vNode->position = vPosition;
                return vNode;
            }
        }
    }
}

constexpr std::array<uint32_t, 1024> VolumeData::getBunny() const {
    return {
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          917504u,     917504u,     917504u,     0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          1966080u,    12531712u,   16742400u,   16742400u,
      16723968u,   16711680u,   8323072u,    4128768u,    2031616u,    0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          6144u,       2063360u,
      16776704u,   33553920u,   33553920u,   33553920u,   33553920u,   33520640u,   16711680u,
      8323072u,    8323072u,    2031616u,    0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          268435456u,  402653184u,  134217728u,  201326592u,  67108864u,   0u,
      0u,          7168u,       2031104u,    16776960u,   33554176u,   33554176u,   33554304u,
      33554176u,   33554176u,   33554176u,   33553920u,   16744448u,   8323072u,    4128768u,
      1572864u,    0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          805306368u,  939524096u,  402653184u,
      478150656u,  260046848u,  260046848u,  260046848u,  125832192u,  130055680u,  67108608u,
      33554304u,   33554304u,   33554304u,   33554304u,   33554304u,   33554304u,   33554304u,
      33554176u,   16776704u,   8355840u,    4128768u,    917504u,     0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      805306368u,  1056964608u, 1056964608u, 528482304u,  528482304u,  260046848u,  260046848u,
      260046848u,  130039296u,  130154240u,  67108739u,   67108807u,   33554375u,   33554375u,
      33554370u,   33554368u,   33554368u,   33554304u,   33554304u,   16776960u,   8330240u,
      4128768u,    393216u,     0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          939524096u,  1040187392u, 1040187392u, 520093696u,
      251658240u,  251658240u,  260046848u,  125829120u,  125829120u,  130088704u,  63045504u,
      33554375u,   33554375u,   33554375u,   33554407u,   33554407u,   33554370u,   33554370u,
      33554374u,   33554310u,   16776966u,   4144642u,    917504u,     0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          15360u,      130816u,     262017u,     4194247u,    33554383u,   67108847u,
      33554415u,   33554407u,   33554407u,   33554375u,   33554375u,   33554318u,   2031502u,
      32262u,      0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          31744u,      130816u,
      262019u,     2097151u,    134217727u,  134217727u,  67108863u,   33554415u,   33554407u,
      33554415u,   33554383u,   2097102u,    982926u,     32262u,      0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          31744u,      130816u,     524263u,     117964799u,  127926271u,
      134217727u,  67108863u,   16777215u,   4194303u,    4194303u,    2097151u,    1048574u,
      65422u,      16134u,      0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          3u,          31751u,
      130951u,     524287u,     252182527u,  261095423u,  261095423u,  59768830u,   2097150u,
      1048574u,    1048575u,    262143u,     131070u,     65534u,      16134u,      0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          7u,          31751u,      130959u,     503840767u,  520617982u,
      529530879u,  261095423u,  1048575u,    1048574u,    1048574u,    524286u,     524287u,
      131070u,     65534u,      16134u,      0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          3u,          1799u,
      32527u,      134348750u,  1040449534u, 1057488894u, 520617982u,  51380223u,   1048575u,
      1048575u,    524287u,     524287u,     524287u,     131070u,     65534u,      15886u,
      6u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          1536u,       3968u,       8175u,       65535u,      1006764030u, 1040449534u,
      1057488894u, 50855934u,   524286u,     524286u,     524287u,     524287u,     524286u,
      262142u,     131070u,     65534u,      32270u,      14u,         6u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          3968u,       8160u,
      8191u,       805371903u,  2080505854u, 2114191358u, 101187582u,  34078718u,   524286u,
      524286u,     524286u,     524286u,     524286u,     524286u,     262142u,     131070u,
      32766u,      8078u,       3590u,       0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          8128u,       8176u,       16383u,      2013331455u, 2080505854u,
      235143166u,  101187582u,  524286u,     1048574u,    1048574u,    1048574u,    1048574u,
      524286u,     524286u,     262142u,     131070u,     32766u,      16382u,      8070u,
      1024u,       0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          8160u,
      8184u,       1879064574u, 2013331455u, 470024190u,  67371006u,   524286u,     1048574u,
      1048574u,    1048574u,    1048574u,    1048574u,    1048574u,    524286u,     524286u,
      262142u,     65534u,      16382u,      8160u,       1024u,       0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          8128u,       8184u,       805322750u,  402718719u,
      134479870u,  524286u,     524286u,     1048574u,    1048574u,    1048574u,    1048574u,
      1048574u,    1048574u,    1048574u,    524286u,     262142u,     65534u,      16382u,
      16368u,      1792u,       0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      3968u,       8184u,       16382u,      131071u,     262142u,     524286u,     1048574u,
      1048574u,    1048574u,    1048574u,    1048574u,    1048574u,    1048574u,    1048574u,
      524286u,     262142u,     65534u,      16382u,      16368u,      1792u,       0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          1792u,       8184u,       16380u,
      65535u,      262143u,     524286u,     524286u,     1048574u,    1048574u,    1048575u,
      1048574u,    1048574u,    1048574u,    1048574u,    524286u,     262142u,     65534u,
      16376u,      16368u,      1792u,       0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          8176u,       16376u,      32767u,      262143u,     524286u,
      1048574u,    1048574u,    1048575u,    1048575u,    1048575u,    1048575u,    1048574u,
      1048574u,    524286u,     262142u,     32766u,      16376u,      8176u,       0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          4032u,
      8184u,       32766u,      262142u,     524286u,     524286u,     1048575u,    1048574u,
      1048574u,    1048574u,    1048574u,    1048574u,    1048574u,    524286u,     262142u,
      32766u,      16376u,      8176u,       0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          384u,        8184u,       32766u,      131070u,
      262142u,     524286u,     1048575u,    1048574u,    1048574u,    1048574u,    1048574u,
      1048574u,    524286u,     524286u,     131070u,     32766u,      16368u,      1920u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          4080u,       32764u,      65534u,      262142u,     524286u,     524286u,
      524286u,     1048574u,    1048574u,    524286u,     524286u,     524286u,     262142u,
      131070u,     32764u,      8160u,       0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          256u,        16376u,
      32760u,      131068u,     262140u,     262142u,     524286u,     524286u,     524286u,
      524286u,     524286u,     262142u,     131070u,     65532u,      16368u,      3840u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          3968u,       32752u,      65528u,      131068u,
      262142u,     262142u,     262142u,     262142u,     262142u,     262142u,     262140u,
      131064u,     32752u,      7936u,       0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          8064u,       32736u,      65528u,      131070u,     131070u,     131070u,
      131070u,     131070u,     131070u,     65532u,      32752u,      8160u,       0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          3456u,
      16376u,      32764u,      65534u,      65534u,      65534u,      32766u,      32764u,
      16380u,      4048u,       0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          48u,         2680u,       8188u,
      8188u,       8188u,       8188u,       4092u,       120u,        16u,         0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          120u,        248u,        508u,        508u,        508u,
      248u,        240u,        0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          96u,
      240u,        504u,        504u,        504u,        240u,        96u,         0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          224u,        224u,
      224u,        0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u,          0u,          0u,          0u,          0u,          0u,
      0u,          0u};
}

void VolumeData::Filter(
  const std::function<float(float, VolumeData::Voxel, VolumeData::Voxel)>& aFunction,
  const AML::uvec3& aSize) {
    assert(mDim != AML::uvec3(0, 0, 0));
    const auto vOldVolume = mVolume;
    const auto vFilter = [&vOldVolume, aSize, &aFunction, this](const AML::uvec3& pos) {
        AML::uvec3 A(std::max(0, static_cast<int32_t>(pos.x) - static_cast<int32_t>(aSize.x)),
                     std::max(0, static_cast<int32_t>(pos.y) - static_cast<int32_t>(aSize.y)),
                     std::max(0, static_cast<int32_t>(pos.z) - static_cast<int32_t>(aSize.z)));
        AML::uvec3 B(
          std::min(static_cast<int32_t>(mDim.x) - 1, static_cast<int32_t>(pos.x + aSize.x)),
          std::min(static_cast<int32_t>(mDim.y) - 1, static_cast<int32_t>(pos.y + aSize.y)),
          std::min(static_cast<int32_t>(mDim.z) - 1, static_cast<int32_t>(pos.z + aSize.z)));
        Voxel vValue;
        float vWeight = 0;
        for (uint32_t z = A.z; z <= B.z; ++z) {
            for (uint32_t y = A.y; y <= B.y; ++y) {
                for (uint32_t x = A.x; x <= B.x; ++x) {
                    //TODO voxelsize is not included here
                    AML::vec3 vDiff = AML::vec3(x, y, z) - static_cast<AML::vec3>(pos);
                    float w = aFunction(AML::sqLength(vDiff), vOldVolume[pos.x][pos.y][pos.z],
                                        vOldVolume[x][y][z]);
                    vValue = static_cast<AML::vec4>(vValue)
                             + static_cast<AML::vec4>(vOldVolume[x][y][z]) * w;
                    vWeight += w;
                }
            }
        }
        mVolume[pos.x][pos.y][pos.z] = vWeight > 0 ? (static_cast<AML::vec4>(vValue) / vWeight) : 0;
    };
    const uint32_t vSliceSize = std::max(1u, mDim.x / 16u);
    const uint32_t vSliceCount = mDim.x / vSliceSize + (mDim.x % vSliceSize == 0 ? 0 : 1);
    const auto generate_slice = [&vFilter, vSliceSize, this](uint32_t aIndex) {
        for (uint32_t z = 0; z < mDim.z; ++z) {
            for (uint32_t y = 0; y < mDim.y; ++y) {
                for (uint32_t x = aIndex * vSliceSize;
                     x < std::min(mDim.x, (aIndex + 1) * vSliceSize); ++x) {
                    vFilter(AML::uvec3(x, y, z));
                }
            }
        }
    };
    std::vector<std::thread> vThreads;
    std::generate_n(
      std::inserter(vThreads, std::begin(vThreads)), vSliceCount,
      [&generate_slice, i = 0]() mutable { return std::thread(generate_slice, i++); });
    for (auto& itr : vThreads) {
        itr.join();
    }
}

/*void VolumeData::ExportDataStats(const std::string& aFilename, uint32_t aDensityCount,
                                 uint32_t aGradientCount) const {
    float densitymin = std::numeric_limits<float>::infinity();
    float densitymax = -std::numeric_limits<float>::infinity();
    float gradientmin = std::numeric_limits<float>::infinity();
    float gradientmax = -std::numeric_limits<float>::infinity();
    const AML::vec3 voxelsize = AML::vec3(1) / AML::vec3(mDim.x, mDim.y, mDim.z);

    auto getGradientMagnitude = [voxelsize, this](float density, uint32_t aX, uint32_t aY,
                                                  uint32_t aZ) -> float {
        if (aX + 1 < mDim.x && aY + 1 < mDim.y && aZ + 1 < mDim.z) {
            auto c000 = density;
            auto c001 = static_cast<AML::vec4>(mVolume[aX][aY][aZ + 1]).w;
            auto c010 = static_cast<AML::vec4>(mVolume[aX][aY + 1][aZ]).w;
            auto c011 = static_cast<AML::vec4>(mVolume[aX][aY + 1][aZ + 1]).w;
            auto c100 = static_cast<AML::vec4>(mVolume[aX + 1][aY][aZ]).w;
            auto c101 = static_cast<AML::vec4>(mVolume[aX + 1][aY][aZ + 1]).w;
            auto c110 = static_cast<AML::vec4>(mVolume[aX + 1][aY + 1][aZ]).w;
            auto c111 = static_cast<AML::vec4>(mVolume[aX + 1][aY + 1][aZ + 1]).w;

            const float x = 0;
            const float y = 0;
            const float z = 0;

            const auto vGradient =
              AML::vec3(-c000 * (-y + 1) * (-z + 1) - c001 * z * (-y + 1) - c010 * y * (-z + 1)
                          - c011 * y * z + c100 * (-y + 1) * (-z + 1) + c101 * z * (-y + 1)
                          + c110 * y * (-z + 1) + c111 * y * z,
                        -c000 * (-x + 1) * (-z + 1) - c001 * z * (-x + 1)
                          + c010 * (-x + 1) * (-z + 1) + c011 * z * (-x + 1) - c100 * x * (-z + 1)
                          - c101 * x * z + c110 * x * (-z + 1) + c111 * x * z,
                        -c000 * (-x + 1) * (-y + 1) + c001 * (-x + 1) * (-y + 1)
                          - c010 * y * (-x + 1) + c011 * y * (-x + 1) - c100 * x * (-y + 1)
                          + c101 * x * (-y + 1) - c110 * x * y + c111 * x * y)
              / voxelsize;
            return AML::dot(vGradient, vGradient);
        }
        return 0.f;
    };
    auto preprocess = [&getGradientMagnitude, &densitymin, &densitymax, &gradientmin, &gradientmax](
                        const auto density, uint32_t aX, uint32_t aY, uint32_t aZ) -> float {
        if (density < densitymin)
            densitymin = density;
        if (density > densitymax)
            densitymax = density;

        auto vGradientMagnitude = getGradientMagnitude(density, aX, aY, aZ);
        if (vGradientMagnitude < gradientmin)
            gradientmin = vGradientMagnitude;
        if (vGradientMagnitude > gradientmax)
            gradientmax = vGradientMagnitude;
        return density;
    };
    MapCoordinate(preprocess);

    std::vector<std::vector<float>> vValues(aDensityCount, std::vector<float>(aGradientCount, 0));
    float vValueMax = 0;
    auto process = [aDensityCount, aGradientCount, &vValueMax, &vValues, &getGradientMagnitude,
                    densitymin, densitymax, gradientmin, gradientmax](
                     const auto density, uint32_t aX, uint32_t aY, uint32_t aZ) -> float {
        auto vGradientMagnitude = getGradientMagnitude(density, aX, aY, aZ);
        uint32_t vDens = (density - densitymin) / (densitymax - densitymin) * (aDensityCount - 1);
        uint32_t vGrad =
          (vGradientMagnitude - gradientmin) / (gradientmax - gradientmin) * (aGradientCount - 1);
        vValues[vDens][vGrad] += 1;
        if (vValues[vDens][vGrad] > vValueMax && (vDens != 0 || vGrad != 0))
            vValueMax = vValues[vDens][vGrad];
        return density;
    };
    MapCoordinate(process);

    std::vector<uint32_t> vRawData(aDensityCount * aGradientCount);
    auto vRawItr = std::begin(vRawData);
    uint32_t count = 0;
    for (auto& d : vValues) {
        for (auto& itr : d) {
            itr /= vValueMax;
            uint8_t c = static_cast<uint8_t>(itr * 255);
            *vRawItr = c + (c << 8) + (c << 16) + ((0xFF) << 24);
            if (c > 0)
                count++;
            vRawItr++;
        }
    }

    stbi_write_bmp(aFilename.c_str(), static_cast<int>(aDensityCount),
                   static_cast<int>(aGradientCount), 4, vRawData.data());
}*/

VolumeData::Voxel::Voxel() noexcept : mData{0, 0} {
}

VolumeData::Voxel::Voxel(const AML::vec4& rgba) noexcept : Voxel(rgba.x, rgba.y, rgba.z, rgba.w) {
}

VolumeData::Voxel::Voxel(VoxelBaseValue r, VoxelBaseValue g, VoxelBaseValue b,
                         VoxelBaseValue a) noexcept {
    mData.x = a;
    mData.x <<= sBitCount;
    mData.x |= b;
    // mData[0] <<= 8;
    mData.y = g;
    mData.y <<= sBitCount;
    mData.y |= r;
}

VolumeData::Voxel::Voxel(float r, float g, float b, float a) noexcept
  : Voxel(static_cast<VoxelBaseValue>(r * sVoxelMaxValue),
          static_cast<VoxelBaseValue>(g * sVoxelMaxValue),
          static_cast<VoxelBaseValue>(b * sVoxelMaxValue),
          static_cast<VoxelBaseValue>(a * sVoxelMaxValue)) {
}

VolumeData::Voxel::operator AML::vec4() const noexcept {
    constexpr uint32_t vMask = sVoxelMaxValue;
    float r = static_cast<float>(mData.y & vMask) / sVoxelMaxValue;
    float g = static_cast<float>((mData.y >> sBitCount) & vMask) / sVoxelMaxValue;
    float b = static_cast<float>(mData.x & vMask) / sVoxelMaxValue;
    float a = static_cast<float>((mData.x >> sBitCount) & vMask) / sVoxelMaxValue;
    return AML::vec4(r, g, b, a);
}

bool VolumeData::Voxel::isBlack() const noexcept {
    constexpr uint32_t vMask = sVoxelMaxValue;
    return mData.y == 0 && (mData.x & (~(static_cast<uint32_t>(vMask) << sBitCount))) == 0;
}

VolumeData::Voxel& VolumeData::Voxel::operator=(const AML::vec4& rgba) noexcept {
    *this = Voxel(rgba);
    return *this;
}

VolumeData::Voxel::operator VoxelData() const noexcept {
    return mData;
}

VolumeData::Voxel VolumeData::GetVoxel(const AML::uvec3& aPos) const {
    return mVolume[aPos.x][aPos.y][aPos.z];
}

void VolumeData::SetVoxel(const Voxel aVoxel, const AML::uvec3& aPos) {
    mVolume[aPos.x][aPos.y][aPos.z] = aVoxel;
}

void VolumeData::Import(const std::string& aFilename) {
    auto vReader = VolumeReader::createReader(aFilename);
    if (vReader == nullptr || VolumeReader::fail()) {
        std::cerr << VolumeReader::error() << std::endl;
        assert(false);
        return;
    }
    const auto vDim = vReader->dim();
    const auto vVoxelSize = vReader->voxelSize();
    SetDimensions(static_cast<AML::uvec3>(vDim));
    // std::set<uint32_t> vMissingZSlices;
    // std::generate_n(std::inserter(vMissingZSlices, std::begin(vMissingZSlices)), vDim.z,
    //                 [i = 0]() mutable { return i++; });
    Map([](const Voxel& v) { return Voxel(AML::vec4(0, 0, 0, 1)); });
    while (vReader->HasSlice()) {
        VolumeReader::Slice vSlice = vReader->GetSlice();
        // std::cout << vSlice.mIndex.x << " " << vSlice.mIndex.y << " " << vSlice.mIndex.z << " - "
        //           << vSlice.mIndexC << " " << vSlice.mIndexT << std::endl;
        // if (vSlice.mIndexC >= 4)
        //     continue;
        // if (vSlice.mIndexC != 0)
        //     continue;
        if (vSlice.mIndexT != 0)
            continue;
        // vMissingZSlices.erase(vSlice.mIndex.z);
        const auto vMax = vSlice.mStream->GetMaxValues();
        // float mx = -std::numeric_limits<float>::infinity();
        // AML::uvec3 mxloc;
        while (vSlice.mStream->Next()) {
            const AML::uvec4 vRgba = vSlice.mStream->Get();
            AML::uvec3 vInd = static_cast<AML::uvec3>(vSlice.mStream->GetCurrentPosition());
            // if (vRgba != decltype(vRgba)(0))
            // std::cout << vInd.x << " " << vInd.y << " " << vInd.z << ": "
            //           << static_cast<uint32_t>(vRgba.x) << " " << static_cast<uint32_t>(vRgba.y)
            //           << " " << static_cast<uint32_t>(vRgba.z) << std::endl;
            AML::vec4 vVecVal = static_cast<AML::vec4>(vRgba) / static_cast<AML::vec4>(vMax + 1);
            // if (vVecVal.x > mx) {
            //     mx = vVecVal.x;
            //     mxloc = vInd;
            // }
            // if (vInd.y < vDim.y / 4) {
            //     vVecVal = AML::lerp(AML::vec4(0, 0, 0, 1), AML::vec4(1, 1, 1, 1),
            //                         static_cast<float>(vInd.x) / vDim.x);
            // }
            // else if (vInd.y < vDim.y / 2) {
            //     vVecVal = static_cast<AML::vec4>(1 << (16 * vInd.x / vDim.x))
            //               / static_cast<AML::vec4>(vMax);
            //     vVecVal.w = 1;
            // }
            // vVecVal.y = 0.00392157;
            // vVecVal.w = 1;
            // if ()
            // vVecVal = AML::vec4(0.5);
            Voxel vVoxel = GetVoxel(vInd);
            vVecVal = vVecVal * vSlice.mColourMask + static_cast<AML::vec4>(vVoxel);
            vVoxel = Voxel(vVecVal);
            // if (vSlice.mIndexC == 0)
            //     std::cout << vVecVal.x << " " << static_cast<AML::vec4>(vVoxel).x << std::endl;
            SetVoxel(vVoxel, vInd);
        }
        // std::cout << vSlice.mIndexC << ": " << mx << std::endl;
        // std::cout << "asd " << std::endl;
    }
    // if (!vMissingZSlices.empty()) {
    //     // TODO should we read another subspace instead?
    //     std::cerr << "Ome tiff file did not contain all slices for C=0,T=0 subspace" << std::endl;
    //     assert(false);
    //     return;
    // }
    // std::cout << "done" << std::endl;
}

void VolumeData::TransformBlackToTransparent() {
    Map([](const Voxel& v) {
        if (v.isBlack())
            return Voxel(AML::vec4(0));
        else
            return v;
    });
}
