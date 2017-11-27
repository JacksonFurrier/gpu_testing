#include "ArrakisVolumeData.h"

#define _USE_MATH_DEFINES
#include <cmath> 
#include <istream>
#include <fstream>

#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */
#include "dcmtk/dcmdata/dctk.h" 
#include "dcmtk/dcmdata/dcpxitem.h"
#include "dcmtk/dcmimgle/dcmimage.h"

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

void ArrakisVolumeData::LoadFromFile(const std::vector<std::string> &aFilenames) 
{
    for (uint32_t z = 0; z < aFilenames.size(); ++z) {
        std::cout<<"Loading file: "<<aFilenames[z]<<std::endl;
        DicomImage vImage(aFilenames[z].c_str());
        EI_Status vResult = vImage.getStatus();
        assert(vResult == EIS_Normal);
        if (vImage.isMonochrome())
        {
            vImage.setMinMaxWindow();
            Uint8 *pixelData = (Uint8 *)(vImage.getOutputData(8)); //bits
            assert(pixelData != NULL);
            uint32_t vHeight = vImage.getHeight();
            uint32_t vWidth = vImage.getWidth();
            std::cout<<vWidth<<"x"<<vHeight<<std::endl;
            if (z == 0) { //set size
                SetDimensions(glm::uvec3(vWidth, vHeight, aFilenames.size()));
            }
            for (uint32_t x = 0; x < vWidth; ++x) {
                for (uint32_t y = 0; y < vHeight; ++y) {
                    mVolume[x][y][z] = static_cast<float>(pixelData[y*vWidth + x]) / 256.f;
                }
            }
        } else {
            assert(false);
        }
    }

    /*
    
    if (vImage.isMonochrome())
    {
        vImage.setMinMaxWindow();
        Uint8 *pixelData = (Uint8 *)(vImage.getOutputData(8 /* bits * /));
        assert(pixelData != NULL);
        uint32_t vHeight = vImage.getHeight();
        uint32_t vWidth = vImage.getWidth();
        assert("I'm gooooodd....." == "");
    } else {
        assert(false);
    }*/



    /*
    OFCondition vResult = EC_Normal;
    // Load file and get pixel data element
    DcmFileFormat vFile;
    vResult = vFile.loadFile(aFilename.c_str());

    assert(!vResult.bad());

    DcmDataset *vData = vFile.getDataset();

    assert(vData != NULL);

    DcmElement* vElement = NULL;

    vResult = vData->findAndGetElement(DCM_PixelData, vElement);
    assert(!(vResult.bad() || vElement == NULL));
    DcmPixelData *vDpix = NULL;

    vDpix = OFstatic_cast(DcmPixelData*, vElement);
    /* Since we have compressed data, we must utilize DcmPixelSequence
        in order to access it in raw format, e. g. for decompressing it
        with an external library.
    * /
    DcmPixelSequence *vDseq = NULL;

    E_TransferSyntax vXferSyntax = EXS_Unknown;
    const DcmRepresentationParameter *vRep = NULL;
    // Find the key that is needed to access the right representation of the data within DCMTK
    vDpix->getOriginalRepresentationKey(vXferSyntax, vRep);
    // Access original data representation and get result within pixel sequence
    vResult = vDpix->getEncapsulatedRepresentation(vXferSyntax, vRep, vDseq);

    if (vResult == EC_Normal) {

        DcmPixelItem* vPixitem = NULL;
        // Access first frame (skipping offset table)
        vDseq->getItem(vPixitem, 1);
        assert(vPixitem == NULL);
        Uint8* VPixData = NULL;
        // Get the length of this pixel item (i.e. fragment, i.e. most of the time, the lenght of the frame)
        Uint32 length = vPixitem->getLength();
        assert(length != 0);
        // Finally, get the compressed data for this pixel item
        vResult = vPixitem->getUint8Array(VPixData);
    } else {
    }

    assert(!vResult.bad());

    //https://stackoverflow.com/questions/28219632/dicom-accessing-compressed-data-dcmtk
    */
}

void ArrakisVolumeData::Write(uint8_t *aPtr) const
{
    glm::uvec4 *vDim = reinterpret_cast<glm::uvec4*>(aPtr);
    (*vDim) = glm::uvec4(mDim, 0);
    glm::vec4 *vSize = reinterpret_cast<glm::vec4*>(aPtr + sizeof(glm::uvec4) / sizeof(uint8_t));
    (*vSize) = glm::vec4(mDim, 1) / static_cast<float>(max(mDim.x, max(mDim.y, mDim.z)));
    float *vData = reinterpret_cast<float*>(aPtr + (sizeof(glm::uvec4) + sizeof(glm::uvec4)) / sizeof(uint8_t));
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
    return sizeof(glm::uvec4) + sizeof(glm::vec4) + mDim.x*mDim.y*mDim.z*sizeof(float);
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

void ArrakisVolumeData::Save(const std::string aFilename) const
{
    /*template <typename T, class... StreamArgs>
    inline std::basic_ostream<StreamArgs...> &
    operator << (std::basic_ostream<StreamArgs...> & out, T const & data) {
            out.write(reinterpret_cast<char const *>(&data), sizeof(T));
            return out;
    }*/
    std::ofstream vOut(aFilename.c_str());
    assert(vOut.is_open());
    vOut.write(reinterpret_cast<char const *>(&mDim.x), sizeof(mDim.x));
    vOut.write(reinterpret_cast<char const *>(&mDim.y), sizeof(mDim.y));
    vOut.write(reinterpret_cast<char const *>(&mDim.z), sizeof(mDim.z));
    for (uint32_t x = 0; x < mDim.x; ++x) {
        for (uint32_t y = 0; y < mDim.y; ++y) {
            for (uint32_t z = 0; z < mDim.z; ++z) {
                vOut.write(reinterpret_cast<char const *>(&mVolume[x][y][z]), sizeof(mVolume[x][y][z]));
            }
        }
    }
}

void ArrakisVolumeData::Load(const std::string aFilename)
{
    std::ifstream vIn(aFilename.c_str());
    assert(vIn.is_open());
    glm::uvec3 vDim;
    vIn.read(reinterpret_cast<char *>(&vDim.x), sizeof(vDim.x));
    vIn.read(reinterpret_cast<char *>(&vDim.y), sizeof(vDim.y));
    vIn.read(reinterpret_cast<char *>(&vDim.z), sizeof(vDim.z));
    SetDimensions(vDim); //sets mDim
    for (uint32_t x = 0; x < mDim.x; ++x) {
        for (uint32_t y = 0; y < mDim.y; ++y) {
            for (uint32_t z = 0; z < mDim.z; ++z) {
                vIn.read(reinterpret_cast<char *>(&mVolume[x][y][z]), sizeof(mVolume[x][y][z]));
            }
        }
    }
}