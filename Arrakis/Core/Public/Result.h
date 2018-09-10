#pragma once

#include <optional>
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
            throw std::exception("unexpected");
        return *reinterpret_cast<const ErrorType*>(mError.get());
    }

    ErrorType& getError() & {
        if (mError == nullptr)
            throw std::exception("unexpected");
        return *reinterpret_cast<ErrorType*>(mError.get());
    }

    ErrorType&& getError() && {
        if (mError == nullptr)
            throw std::exception("unexpected");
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
    explicit GeneralResult(const GeneralResult&) = delete;
    GeneralResult& operator=(const GeneralResult&) = delete;

    static_assert(sizeof...(ResultTypes) >= 2);

    std::optional<std::tuple<ResultTypes...>> mResults;

  public:
    template <typename Arg1, typename... Args>
    constexpr GeneralResult(Arg1&& arg1, Args&&... args) /*TODO: noexcept*/
      : mResults({std::forward<Arg1>(arg1), std::forward<Args>(args)...}) {}

    GeneralResult(GeneralResult&& other) noexcept
      : internal::ResultBase<ErrorType>(std::move(other)), mResults(std::move(other.mResults)) {}

    GeneralResult(ErrorType&& error)
      : internal::ResultBase<ErrorType>(makeUnique<ErrorType>(std::move(error))) {}

    GeneralResult& operator=(std::tuple<ResultTypes...>&& tup) /*TODO noexcept*/ {
        mResults.emplace(std::move(tup));
        mError.reset();
        return *this;
    }

    GeneralResult& operator=(ErrorType&& error) {
        mResults.reset();
        mError = makeUnique<ErrorType>(std::move(error));
        return *this;
    }

    const std::tuple<ResultTypes...>& operator*() const& { return mResult.value(); }

    std::tuple<ResultTypes...>& operator*() & { return mResult.value(); }

    std::tuple<ResultTypes...>&& operator*() && { return std::move(mResult.value()); }

    template <size_t I>
    const typename std::tuple_element<I, std::tuple<ResultTypes...>>::type& get() const& {
        if (isError())
            throw getError();
        return std::get<I>(mResults.value());
    }

    template <size_t I>
    typename std::tuple_element<I, std::tuple<ResultTypes...>>::type& get() & {
        if (isError())
            throw getError();
        return std::get<I>(mResults.value());
    }

    template <size_t I>
    typename std::tuple_element<I, std::tuple<ResultTypes...>>::type&& get() && {
        if (isError())
            throw getError();
        return std::get<I>(std::move(mResults.value()));
    }
};

template <typename ErrorType, typename ResultType>
class GeneralResult<ErrorType, ResultType> : public internal::ResultBase<ErrorType>
{
    ARRAKIS_NOT_COPYABLE(GeneralResult);

    std::optional<ResultType> mResult;

  public:
    constexpr GeneralResult(ResultType&& val) /*TODO: noexcept*/ : mResult(std::move(val)) {}

    GeneralResult(GeneralResult&& other) noexcept
      : internal::ResultBase<ErrorType>(std::move(other)), mResult(std::move(other.mResult)) {}

    GeneralResult(ErrorType&& error)
      : internal::ResultBase<ErrorType>(makeUnique<ErrorType>(std::move(error))) {}

    GeneralResult& operator=(ResultType&& val) /*TODO: noexcept*/ {
        mResult.emplace(std::move(val));
        mError.reset();
        return *this;
    }

    GeneralResult& operator=(ErrorType&& error) {
        mResult.reset();
        mError = makeUnique<ErrorType>(std::move(error));
        return *this;
    }

    const ResultType& operator*() const& { return mResult.value(); }

    ResultType& operator*() & { return mResult.value(); }

    ResultType&& operator*() && { return std::move(mResult.value()); }

    const ResultType& get() const& {
        if (isError())
            throw getError();
        return mResult.value();
    }

    ResultType& get() & {
        if (isError())
            throw getError();
        return mResult.value();
    }

    ResultType&& get() && {
        if (isError())
            throw getError();
        return mResult.value();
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
        mError = std::move(res.mError);
        return *this;
    }

    GeneralResult& operator=(ErrorType&& error) {
        mError = makeUnique<ErrorType>(std::move(error));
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

//#define RETURN()
#define RETURN_IF_ERROR(expr)                                     \
    do {                                                          \
        auto _x = (expr);                                         \
        if (_x.isError()) {                                       \
            return _INTERNAL_ADD_FRAME(std::move(_x.getError())); \
        }                                                         \
    } while (false)

#define _INNER_RETURN_OR_CREATE(var, expr, counter)                      \
    auto _res##counter = (expr);                                         \
    if (_res##counter.isError())                                         \
        return _INTERNAL_ADD_FRAME(std::move(_res##counter.getError())); \
    auto&& var = *_res##counter

#define RETURN_OR_CREATE(var, expr) _INNER_RETURN_OR_CREATE(var, (expr), __COUNTER__)

#define _INNER_RETURN_OR_ASSIGN(var, expr, counter) \
    _INNER_RETURN_OR_CREATE(_res##counter, (expr)); \
    var = std::move(*_res##counter)

#define RETURN_OR_ASSIGN(var, expr) _INNER_RETURN_OR_ASSIGN(var, (expr), __COUNTER__)

}  // namespace Arrakis
