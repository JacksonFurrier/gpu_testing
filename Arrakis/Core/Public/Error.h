#pragma once

#include <exception>

#include "Core/Public/UniquePtr.h"
#include "Core/export.h"

namespace Arrakis
{
namespace internal
{
class ARRAKIS_CORE_EXPORT ErrorBase : public std::exception
{
    const char* mMessage;
    const char* mFile;
    uint32_t mLine;
    UniquePtr<ErrorBase> mCausedBy;

  protected:
    ErrorBase(const char* message, const char* file, uint32_t line) noexcept;
    ErrorBase(ErrorBase&& other, const char* file, uint32_t line);

    ErrorBase(const ErrorBase& other);
    ErrorBase(ErrorBase&& other) noexcept;

  public:
    ~ErrorBase() noexcept;

    virtual char const* what() const noexcept override;

    const char* msg() const noexcept;
    uint32_t line() const noexcept;
};
}  // namespace internal

template <typename SpecialErrorCodeType>
class [[nodiscard]] GeneralError final : public internal::ErrorBase {
    static_assert(std::is_enum<SpecialErrorCodeType>::value, "Should be an enum!");
    SpecialErrorCodeType mErrorCode;

  public:
    GeneralError(GeneralError && other, const char* file, uint32_t line) noexcept
      : ErrorBase(std::move(other), file, line), mErrorCode(std::move(other.mErrorCode)) {}

    GeneralError(SpecialErrorCodeType errorCode, const char* file, uint32_t line) noexcept
      : ErrorBase(typeid(SpecialErrorCodeType).name() /*TODO:MP copy*/, file, line),
        mErrorCode(errorCode) {}

    GeneralError(const GeneralError& other) = default;
    GeneralError(GeneralError && other) noexcept = default;

    virtual ~GeneralError() noexcept {}

    constexpr bool is(SpecialErrorCodeType errorCode) const noexcept {
        return errorCode == mErrorCode;
    }

    constexpr SpecialErrorCodeType get() const noexcept { return mErrorCode; }
};

template <>
class ARRAKIS_CORE_EXPORT [[nodiscard]] GeneralError<void> final : public internal::ErrorBase {
  public:
    GeneralError(GeneralError && other, const char* file, uint32_t line) noexcept
      : ErrorBase(std::move(other), file, line) {}

    GeneralError(const char* message, const char* file, uint32_t line)
      : ErrorBase(message, file, line) {}

    GeneralError(const GeneralError& other);
    GeneralError(GeneralError && other) noexcept;

    virtual ~GeneralError() noexcept;
};

using Error = GeneralError<void>;

template <typename SpecErrorEnumT>
using SpecError = GeneralError<SpecErrorEnumT>;
}  // namespace Arrakis

#define ERROR(message) Arrakis::Error(message, __FILE__, __LINE__)

#define SPEC_ERROR(value) \
    Arrakis::SpecError<std::decay<decltype(value)>::type>(value, __FILE__, __LINE__)
