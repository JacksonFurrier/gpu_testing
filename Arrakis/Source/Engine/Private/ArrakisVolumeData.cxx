#include "ArrakisVolumeData.h"

#if defined(NDEBUG) && defined(__GNUC__)
#define U_ASSERT_ONLY __attribute__((unused))
#else
#define U_ASSERT_ONLY
#endif

void ArrakisVolumeData::ResizeVolume()
{
    mVolume.resize(mDim.x);
    for (uint32_t i = 0; i < mDim.x; ++i) {
        mVolume[i].resize(mDim.y);
        for (uint32_t j = 0; j < mDim.y; ++j) {
            mVolume[i][j].resize(mDim.z);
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
    ResizeVolume();
}

VkDeviceSize ArrakisVolumeData::GetBufferSize() const
{
    return sizeof(glm::uvec3) + mDim.x*mDim.y*mDim.z*sizeof(float);
}