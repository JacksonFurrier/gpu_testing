#include "Core/Public/Error.h"

namespace Arrakis
{
namespace internal
{
ErrorBase::ErrorBase(const char* message, const char* file, uint32_t line) noexcept
  : mMessage(message), mFile(file), mLine(line) {
}

ErrorBase::ErrorBase(ErrorBase&& other, const char* file, uint32_t line)
  : mMessage(), mFile(file), mLine(line) {
    if (file != mFile || line != mLine) {
        mCausedBy.reset(new ErrorBase(std::move(other)));
        mMessage = other.mMessage;
    }
    else {
        mMessage = std::move(other.mMessage);
    }
}

ErrorBase::ErrorBase(const ErrorBase& other)
  : mMessage(other.mMessage), mFile(other.mFile), mLine(other.mLine) {
    if (other.mCausedBy != nullptr)
        mCausedBy.reset(new ErrorBase(*other.mCausedBy));
}

ErrorBase::ErrorBase(ErrorBase&& other) noexcept = default;

ErrorBase::~ErrorBase() noexcept = default;

char const* ErrorBase::what() const noexcept {
    return mMessage;  //TODO:MP
}

char const* ErrorBase::msg() const noexcept {
    return mMessage;
}

uint32_t ErrorBase::line() const noexcept {
    return mLine;
}

}  // namespace internal

GeneralError<void>::GeneralError(const GeneralError& other) = default;

GeneralError<void>::GeneralError(GeneralError&& other) noexcept = default;

GeneralError<void>::~GeneralError() noexcept {
}
}  // namespace Arrakis