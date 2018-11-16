#pragma once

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
