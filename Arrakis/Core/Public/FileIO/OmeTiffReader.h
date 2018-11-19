#pragma once

/*
 * TODO test the following
 * + Endianness
 * + Reading on OmeVector, where the data is not pointed to
 * + Are all fields working?
 * + Are unkwown fields skipped properly?
 * 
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
