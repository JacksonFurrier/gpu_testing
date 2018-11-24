#pragma once

/*
 * TODO test the following
 * + Endianness
 * + Reading on OmeVector, where the data is not pointed to
 * + Are all fields working?
 * + Are unkwown fields skipped properly?
 * + Are undefined fields skipped properly?
 * + Planar configuration
 * + Non-whole byte data
 * 
 * TODO add better error handling
 */

#include "VolumeReader.h"

#include <fstream>
#include <string>

class OmeTiffReader final : public VolumeReader
{
  public:
    OmeTiffReader(std::ifstream&& aInput);

    DimVec dim() override;
    SizeVec voxelSize() override;

  protected:
  private:
    std::ifstream mInput;
};
