#pragma once

#include <iostream>

#include "Core/export.h"

#include "Core/Public/AML/aml.hpp"
#include "Core/Public/UniquePtr.h"

class ARRAKIS_CORE_EXPORT VolumeReader
{
  public:
    using ColorBaseType = uint32_t;
    using DimVec = AML::vec<size_t, 3>;
    using SizeVec = AML::vec<float, 3>;

    using Ptr = UniquePtr<VolumeReader>;
    static Ptr createReader(const std::string& aFilename);

    virtual ~VolumeReader() = default;

    static bool fail() noexcept;
    static std::string error() noexcept;

    virtual DimVec dim() = 0;
    virtual SizeVec voxelSize() = 0;

    template <typename BaseType>
    class RgbaStream
    {
      public:
        virtual ~RgbaStream() = default;

        virtual bool Next() = 0;
        virtual AML::vec<BaseType, 4> Get() const = 0;
        virtual DimVec GetCurrentPosition() const noexcept = 0;
        virtual BaseType GetMaxValue(const uint32_t aComponentIndex) const = 0;
        virtual AML::vec<BaseType, 4> GetMaxValues() const noexcept = 0;

      protected:
      private:
    };

    struct Slice
    {
        DimVec mIndex;
        size_t mIndexC = 0;
        size_t mIndexT = 0;

        size_t mImageLength = 0;
        size_t mImageWidth = 0;

        AML::vec<float, 4> mColourMask;

        UniquePtr<RgbaStream<ColorBaseType>> mStream = nullptr;
    };

    virtual bool HasSlice() const = 0;

    virtual Slice GetSlice() = 0;

  protected:
    static std::string sError;

  private:
};
