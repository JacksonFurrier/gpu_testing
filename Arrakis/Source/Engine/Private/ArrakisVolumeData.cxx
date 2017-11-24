#include "ArrakisVolumeData.h"

#define _USE_MATH_DEFINES
#include <cmath> 

#include "dcmtk/config/osconfig.h"
#include "dcmtk/dcmdata/dctk.h"
#include "dcmtk/dcmdata/dcpxitem.h"

#ifndef M_PI
    #define M_PI 3.14159265358979323846
#endif

void ArrakisVolumeData::ResizeVolume(const glm::uvec3 &aDim)
{
    //std::vector::resize keeps the original values with index lower than the new size
    mVolume.resize(aDim.x);
    for (uint32_t i = 0; i < aDim.x; ++i) {
        mVolume[i].resize(aDim.y);
        for (uint32_t j = 0; j < aDim.y; ++j) {
            mVolume[i][j].resize(aDim.z);
        }
    }
}

void ArrakisVolumeData::LoadTest(const glm::uvec3 &aDim)
{
    SetDimensions(aDim);
    for (uint32_t i = 0; i < mDim.x; ++i) {
        for (uint32_t j = 0; j < mDim.y; ++j) {
            for (uint32_t k = 0; k < mDim.z; ++k) {
                glm::vec3 vPos((float)i/mDim.x,(float)j/mDim.x,(float)k/mDim.x);
                vPos *= M_PI;
                mVolume[i][j][k] = sin(vPos.x) * sin(vPos.y) * sin(vPos.z) > 0.5 ? 1 : 0;
            }
        }
    }
}

void ArrakisVolumeData::LoadBunny()
{
    SetDimensions(glm::uvec3(32,32,32));
    for (uint32_t i = 0; i < mDim.x; ++i) {
        for (uint32_t j = 0; j < mDim.y; ++j) {
            for (uint32_t k = 0; k < mDim.z; ++k) {
                mVolume[i][j][k] = (PACKEDBUNNY[i*32 + k] & (1 << j)) ? 1.0f : 0.0f;
            }
        }
    }
}

void ArrakisVolumeData::LoadFromFile(const std::string &aFilename) 
{
    //TODO
    //OFCondition result = EC_Normal;
    // Load file and get pixel data element
    //DcmFileFormat dfile;
    //result = dfile.loadFile("example.dcm");
}

void ArrakisVolumeData::Write(uint8_t *aPtr) const
{
    glm::uvec3 *vDim = reinterpret_cast<glm::uvec3*>(aPtr);
    (*vDim) = mDim;
    float *vData = reinterpret_cast<float*>(aPtr + sizeof(glm::uvec3) / sizeof(uint8_t));
    for (uint32_t x = 0; x < mDim.x; ++x) {
        for (uint32_t y = 0; y < mDim.y; ++y) {
            for (uint32_t z = 0; z < mDim.z; ++z) {
                uint32_t vCoord = z*mDim.y*mDim.x + mDim.x*y + x;
                vData[vCoord] = mVolume[x][y][z];
            }
        }
    }
}

void ArrakisVolumeData::SetDimensions(const glm::uvec3 &aDim)
{
    mDim = aDim;
    ResizeVolume(mDim);
}

VkDeviceSize ArrakisVolumeData::GetBufferSize() const
{
    return sizeof(glm::uvec3) + mDim.x*mDim.y*mDim.z*sizeof(float);
}

void ArrakisVolumeData::Rescale(const glm::uvec3 &aDim)
{    
    std::vector<std::vector<std::vector<Density> > > vVolume = mVolume;
    ResizeVolume(aDim);
    glm::vec3 vRate = mDim;
    vRate /= aDim;
    for (uint32_t x = 0; x < aDim.x; ++x) {
        for (uint32_t y = 0; y < aDim.y; ++y) {
            for (uint32_t z = 0; z < aDim.z; ++z) {
                glm::uvec3 vMinPos((float)x*vRate.x,(float)y*vRate.y,(float)z*vRate.z);
                glm::uvec3 vMaxPos((float)(x+1)*vRate.x-1,(float)(y+1)*vRate.y-1,(float)(z+1)*vRate.z-1);
                vMaxPos = glm::vec3(max(vMaxPos.x, vMinPos.x), max(vMaxPos.y, vMinPos.y), max(vMaxPos.z, vMinPos.z));
                mVolume[x][y][z] = 0;
                for (uint32_t x2 = vMinPos.x; x2 <= vMaxPos.x; ++x2) {
                    for (uint32_t y2 = vMinPos.y; y2 <= vMaxPos.y; ++y2) {
                        for (uint32_t z2 = vMinPos.z; z2 <= vMaxPos.z; ++z2) {
                            mVolume[x][y][z] += vVolume[x2][y2][z2];
                        }
                    }
                }
                glm::uvec3 vSize = glm::uvec3(1) + vMaxPos - vMinPos;
                mVolume[x][y][z] /= (float)(vSize.x*vSize.y*vSize.z); //use the average
            }
        }
    }
    mDim = aDim;
}