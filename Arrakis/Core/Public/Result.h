#pragma once

#ifndef ARRAKIS_MACOS
#    include <optional>
#else
#    include <experimental/optional>
namespace std
{
using experimental::optional;
}
#endif

#include <tuple>

#include "Common/Language.h"
#include "Core/Public/Error.h"
#include "Core/export.h"

namespace Arrakis
{
namespace internal
{
template <typename ErrorType>
class ResultBase
{
    ARRAKIS_NOT_COPYABLE(ResultBase);

  protected:
    UniquePtr<internal::ErrorBase> mError;  //TODO:MP could be std::variant

    constexpr ResultBase() noexcept {}

    ResultBase(ResultBase&& other) noexcept : mError(std::move(other.mError)) {}

    ResultBase(UniquePtr<internal::ErrorBase> error) noexcept : mError(error.release()) {}

    ~ResultBase() noexcept {}

  public:
    const ErrorType& getError() const& {
        if (mError == nullptr)
            throw std::exception();
        return *reinterpret_cast<const ErrorType*>(mError.get());
    }

    ErrorType& getError() & {
        if (mError == nullptr)
            throw std::exception();
        return *reinterpret_cast<ErrorType*>(mError.get());
    }

    ErrorType&& getError() && {
        if (mError == nullptr)
            throw std::exception();
        return std::move(*reinterpret_cast<ErrorType*>(mError.get()));
    }

    bool isError() const noexcept { return mError != nullptr; }
};

}  // namespace internal

//TODO:MP nodiscard
template <typename ErrorType, typename... ResultTypes>
class GeneralResult;

template <typename ErrorType, typename... ResultTypes>
class GeneralResult : public internal::ResultBase<ErrorType>
{
    ARRAKIS_NOT_COPYABLE(GeneralResult);

    static_assert(sizeof...(ResultTypes) >= 2);

    std::optional<std::tuple<ResultTypes...>> mResults;

  public:
    template <typename Arg1, typename... Args>
    constexpr GeneralResult(Arg1&& arg1, Args&&... args) /*TODO: noexcept*/
      : mResults(std::in_place, std::forward<Arg1>(arg1), std::forward<Args>(args)...) {}

    GeneralResult(GeneralResult&& other) noexcept
      : internal::ResultBase<ErrorType>(std::move(other)), mResults(std::move(other.mResults)) {}

    GeneralResult(ErrorType&& error)
      : internal::ResultBase<ErrorType>(makeUnique<ErrorType>(std::move(error))) {}

    GeneralResult& operator=(std::tuple<ResultTypes...>&& tup) /*TODO noexcept*/ {
        mResults.emplace(std::move(tup));
        this->mError.reset();
        return *this;
    }

    GeneralResult& operator=(ErrorType&& error) {
#ifndef ARRAKIS_MACOS
        mResults.reset();
#endif
        this->mError = makeUnique<ErrorType>(std::move(error));
        return *this;
    }

    const std::tuple<ResultTypes...>& operator*() const& { return *mResults; }

    std::tuple<ResultTypes...>& operator*() & { return *mResults; }

    std::tuple<ResultTypes...>&& operator*() && { return std::move(*mResults); }

    template <size_t I>
    const typename std::tuple_element<I, std::tuple<ResultTypes...>>::type& get() const& {
        if (this->isError())
            throw this->getError();
        return std::get<I>(*mResults);
    }

    template <size_t I>
    typename std::tuple_element<I, std::tuple<ResultTypes...>>::type& get() & {
        if (this->isError())
            throw this->getError();
        return std::get<I>(*mResults);
    }

    template <size_t I>
    typename std::tuple_element<I, std::tuple<ResultTypes...>>::type&& get() && {
        if (this->isError())
            throw this->getError();
        return std::get<I>(std::move(*mResults));
    }
};

template <typename ErrorType, typename ResultType>
class GeneralResult<ErrorType, ResultType> : public internal::ResultBase<ErrorType>
{
    ARRAKIS_NOT_COPYABLE(GeneralResult);

    std::optional<ResultType> mResult;

  public:
    constexpr GeneralResult(ResultType&& val) /*TODO: noexcept*/
      : mResult(std::in_place, std::move(val)) {}

    GeneralResult(GeneralResult&& other) noexcept
      : internal::ResultBase<ErrorType>(std::move(other)), mResult(std::move(other.mResult)) {}

    GeneralResult(ErrorType&& error)
      : internal::ResultBase<ErrorType>(makeUnique<ErrorType>(std::move(error))) {}

    GeneralResult& operator=(ResultType&& val) /*TODO: noexcept*/ {
        mResult.emplace(std::move(val));
        this->mError.reset();
        return *this;
    }

    GeneralResult& operator=(ErrorType&& error) {
#ifndef ARRAKIS_MACOS
        mResult.reset();
#endif
        this->mError = makeUnique<ErrorType>(std::move(error));
        return *this;
    }

    const ResultType& operator*() const& { return *mResult; }

    ResultType& operator*() & { return *mResult; }

    ResultType&& operator*() && { return std::move(*mResult); }

    const ResultType& get() const& {
        if (this->isError())
            throw this->getError();
        return *mResult;
    }

    ResultType& get() & {
        if (this->isError())
            throw this->getError();
        return *mResult;
    }

    ResultType&& get() && {
        if (this->isError())
            throw this->getError();
        return *mResult;
    }
};

template <typename ErrorType>
class GeneralResult<ErrorType> : public internal::ResultBase<ErrorType>
{
    ARRAKIS_NOT_COPYABLE(GeneralResult);

  public:
    constexpr GeneralResult() noexcept {}

    GeneralResult(GeneralResult&& other) noexcept = default;

    GeneralResult(ErrorType&& error)
      : internal::ResultBase<ErrorType>(makeUnique<ErrorType>(std::move(error))) {}

    GeneralResult& operator=(GeneralResult&& res) {
        this->mError = std::move(res.mError);
        return *this;
    }

    GeneralResult& operator=(ErrorType&& error) {
        this->mError = makeUnique<ErrorType>(std::move(error));
        return *this;
    }
};

template <typename... ResultTypes>
using Result = GeneralResult<Error, ResultTypes...>;

template <typename ErrorCodeEnum, typename... ResultTypes>
using SpecResult = GeneralResult<SpecError<ErrorCodeEnum>, ResultTypes...>;

namespace internal
{
template <typename ErrorT>
ErrorT addFrame(ErrorT&& err, const char* file, uint32_t line) {
    return ErrorT(std::move(err), file, line);
}
}  // namespace internal

#define _INTERNAL_ADD_FRAME(err) Arrakis::internal::addFrame((err), __FILE__, __LINE__)

#define RETURN(...)                                           \
    auto _x = (__VA_ARGS__);                                  \
    if (_x.isError()) {                                       \
        return _INTERNAL_ADD_FRAME(std::move(_x.getError())); \
    }                                                         \
    return _x;

#define RETURN_IF_ERROR(...)                                      \
    do {                                                          \
        auto _x = (__VA_ARGS__);                                  \
        if (_x.isError()) {                                       \
            return _INTERNAL_ADD_FRAME(std::move(_x.getError())); \
        }                                                         \
    } while (false)

#define _INNER_RETURN_OR_CREATE(var, counter, ...)                       \
    auto _res##counter = (__VA_ARGS__);                                  \
    if (_res##counter.isError())                                         \
        return _INTERNAL_ADD_FRAME(std::move(_res##counter.getError())); \
    auto&& var = *_res##counter

#define RETURN_OR_CREATE(var, ...) _INNER_RETURN_OR_CREATE(var, __COUNTER__, __VA_ARGS__)

#define _INNER_RETURN_OR_ASSIGN(var, counter, ...)       \
    _INNER_RETURN_OR_CREATE(_res##counter, __VA_ARGS__); \
    var = std::move(*_res##counter)

#define RETURN_OR_ASSIGN(var, ...) _INNER_RETURN_OR_ASSIGN(var, __COUNTER__, __VA_ARGS__)

#define HANDLE_IF_ERROR(var, ...)                 \
    if (auto _x = (__VA_ARGS__); !_x.isError()) { \
    }                                             \
    else if (auto&& var = _x.getError(); false) { \
    }                                             \
    else

//TODO
//#define MAP_AND_RETUN_IF_ERROR(newError, ...)
//do {
//    auto _x = (__VA_ARGS__);
//    if (_x.isError()) {
//        return newError.addCausedBy(_x.getError());
//    }
//} while (false)

}  // namespace Arrakis
