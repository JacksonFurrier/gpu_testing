#pragma once

#include <iostream>

#include "Core/export.h"

#include "Core/Public/AML/aml.hpp"
#include "Core/Public/UniquePtr.h"

class ARRAKIS_CORE_EXPORT VolumeReader
{
  public:
    using DimVec = AML::vec<size_t, 3>;
    using SizeVec = AML::vec<float, 3>;

    using Ptr = UniquePtr<VolumeReader>;
    static Ptr createReader(const std::string& aFilename);

    virtual ~VolumeReader() = default;

    static bool fail() noexcept;
    static std::string error() noexcept;

    virtual DimVec dim() = 0;
    virtual SizeVec voxelSize() = 0;

    struct Slice
    {
        DimVec mIndex;
        size_t mIndexC;
        size_t mIndexT;

        size_t mImageLength;
        size_t mImageWidth;
    };

    virtual bool HasSlice() const = 0;

    virtual Slice GetSlice() = 0;

  protected:
    static std::string sError;

  private:
};
