#include "catch2/catch.hpp"

#include <iostream>

#include "Common/Diagnostic.h"
#include "Common/Language.h"
#include "Core/Public/Result.h"

namespace Arrakis::Test
{
namespace
{
ARRAKIS_DIAGNOSTIC_PUSH()
ARRAKIS_DIAGNOSTIC_IGNORED(ARRAKIS_WARNING_UNUSED_FUNCTION)
Result<> returnGivenResult(Result<>& r) {
    return std::move(r);
    // return r; sould fail: RVO cant work.
    //  TODO:MP check it sometimes
}
ARRAKIS_DIAGNOSTIC_POP()

struct What
{
    enum Type
    {
        Constructed,
        CopyConstructed,
        MoveConstructed,
        CopyAssigned,
        MoveAssigned,
        CalledAsLeftVal,
        CalledAsRightVal
    };

    std::vector<Type> action;

    What() : action({Constructed}) {}
    What(const What& other) : action(other.action) { action.push_back(CopyConstructed); }
    What(What&& other) : action(other.action) { action.push_back(MoveConstructed); }

    What& operator=(const What& other) {
        action = other.action;
        action.push_back(CopyAssigned);
        return *this;
    }
    What& operator=(What&& other) {
        action = other.action;
        action.push_back(MoveAssigned);
        return *this;
    }

    void call() & { action.push_back(CalledAsLeftVal); }
    void call() && { action.push_back(CalledAsRightVal); }
};

// For nicer error message
std::ostream& operator<<(std::ostream& os, const What::Type& t) {
    switch (t) {
        case What::Constructed:
            os << "Constructed";
            return os;
        case What::CopyConstructed:
            os << "CopyConstructed";
            return os;
        case What::MoveConstructed:
            os << "MoveConstructed";
            return os;
        case What::CopyAssigned:
            os << "CopyAssigned";
            return os;
        case What::MoveAssigned:
            os << "MoveAssigned";
            return os;
        case What::CalledAsLeftVal:
            os << "CalledAsLeftVal";
            return os;
        case What::CalledAsRightVal:
            os << "CalledAsRightVal";
            return os;
    }
}

using Equals = Catch::Vector::EqualsMatcher<What::Type>;
}  // namespace

TEST_CASE("Arrakis::Result<>") {
    {
        auto func = []() -> Result<> { return {}; };
        {
            auto res = func();
            REQUIRE(res.isError() == false);
        }
        auto func_return_func = [&]() -> Result<> { return func(); };
        auto res = func_return_func();
        REQUIRE(res.isError() == false);
    }
    {
        auto func = []() -> Result<> { return Result<>(); };
        auto res = func();
        REQUIRE(res.isError() == false);
    }
    {
        auto func = []() -> Result<> {
            Result<> res;
            return res;
        };
        auto res = func();
        REQUIRE(res.isError() == false);
    }
    const char errMsg[] = "TestResultErrorMsg";
    {
        auto func = [&]() -> Result<> { return Error(errMsg, __FILE__, __LINE__); };
        {
            auto res = func();
            REQUIRE(res.isError() == true);
            REQUIRE(res.getError().msg() == std::string(errMsg));
        }
        auto func_return_func = [&]() -> Result<> { return func(); };
        auto res = func_return_func();
        REQUIRE(res.isError() == true);
        REQUIRE(res.getError().msg() == std::string(errMsg));
    }
    {
        auto func = [&]() -> Result<> { return Result<>(Error(errMsg, __FILE__, __LINE__)); };
        auto res = func();
        REQUIRE(res.isError() == true);
    }
}

Result<> retunEmptyResultOrError(bool initWithError, bool returnWithError) {
    if (initWithError) {
        Result<> res(Error("retunEmptyResultOrError", __FILE__, __LINE__));
        if (!returnWithError)
            res = {};
        return res;  //RVO
    }
    else {
        Result<> res;
        if (returnWithError)
            res = Error("retunEmptyResultOrError", __FILE__, __LINE__);
        return res;  //RVO
    }
}

TEST_CASE("retunEmptyResultOrError") {
    REQUIRE(retunEmptyResultOrError(true, false).isError() == false);
    REQUIRE(retunEmptyResultOrError(false, false).isError() == false);
    REQUIRE(retunEmptyResultOrError(true, true).isError() == true);
    REQUIRE(retunEmptyResultOrError(false, true).isError() == true);
}

TEST_CASE("Arrakis::Result<int>") {
    {
        auto func = []() -> Result<int> { return 3; };
        {
            auto res = func();
            REQUIRE(res.isError() == false);
            REQUIRE(res.get() == 3);
        }
        auto func_return_func = [&]() -> Result<int> { return func(); };
        auto res = func_return_func();
        REQUIRE(res.isError() == false);
        REQUIRE(res.get() == 3);
    }
    {
        auto func = []() -> Result<int> { return Result<int>(3); };
        auto res = func();
        REQUIRE(res.isError() == false);
        REQUIRE(res.get() == 3);
    }
    {
        auto func = []() -> Result<int> {
            Result<int> res(3);
            return res;
        };
        auto res = func();
        REQUIRE(res.isError() == false);
        REQUIRE(res.get() == 3);
    }
    const char errMsg[] = "TestResultErrorMsg";
    {
        auto func = [&]() -> Result<int> { return Error(errMsg, __FILE__, __LINE__); };
        {
            auto res = func();
            REQUIRE(res.isError() == true);
            REQUIRE(res.getError().msg() == std::string(errMsg));
        }
        auto func_return_func = [&]() -> Result<int> { return func(); };
        auto res = func_return_func();
        REQUIRE(res.isError() == true);
        REQUIRE(res.getError().msg() == std::string(errMsg));
    }
    {
        auto func = [&]() -> Result<int> { return Result<int>(Error(errMsg, __FILE__, __LINE__)); };
        auto res = func();
        REQUIRE(res.isError() == true);
    }
}

TEST_CASE("Arrakis::Result<What>") {
    {
        auto func = []() -> Result<What> { return {{}}; };
        {
            auto res = func();
            REQUIRE(res.isError() == false);
            REQUIRE_THAT(res.get().action, Equals({What::Constructed, What::MoveConstructed}));
        }
        auto func_return_func = [&]() -> Result<What> { return func(); };
        auto res = func_return_func();
        REQUIRE(res.isError() == false);
        REQUIRE_THAT(res.get().action, Equals({What::Constructed, What::MoveConstructed}));
    }
}

Result<int> retunIntResultOrError(bool initWithError, bool returnWithError) {
    if (initWithError) {
        Result<int> res(Error("retunIntResultOrError", __FILE__, __LINE__));
        if (!returnWithError)
            res = 3;
        return res;  //RVO
    }
    else {
        Result<int> res(3);
        if (returnWithError)
            res = Error("retunIntResultOrError", __FILE__, __LINE__);
        return res;  //RVO
    }
}

TEST_CASE("retunIntResultOrError") {
    {
        auto res = retunIntResultOrError(true, false);
        REQUIRE(res.isError() == false);
        REQUIRE(res.get() == 3);
    }
    {
        auto res = retunIntResultOrError(false, false);
        REQUIRE(res.isError() == false);
        REQUIRE(res.get() == 3);
    }
    {
        auto res = retunIntResultOrError(true, true);
        REQUIRE(res.isError() == true);
    }
    {
        auto res = retunIntResultOrError(false, true);
        REQUIRE(res.isError() == true);
    }
}

TEST_CASE("Arrakis::Result<int,bool>") {
    {
        Result<int, bool> a({3, true});
        REQUIRE_FALSE(a.isError());
        REQUIRE(a.get<0>() == 3);
        REQUIRE(a.get<1>() == true);
    }
    {
        Result<int, bool> a(3, true);
        REQUIRE_FALSE(a.isError());
        REQUIRE(a.get<0>() == 3);
        REQUIRE(a.get<1>() == true);
    }
    {
        Result<int, bool> a{3, true};
        REQUIRE_FALSE(a.isError());
        REQUIRE(a.get<0>() == 3);
        REQUIRE(a.get<1>() == true);

        a = std::make_tuple(4, false);
        REQUIRE_FALSE(a.isError());
        REQUIRE(a.get<0>() == 4);
        REQUIRE(a.get<1>() == false);
    }
    {
        Result<int, bool> a{Error("", "", 1)};
        REQUIRE(a.isError());
        REQUIRE(a.getError().line() == 1);
    }
    {
        Result<int, bool> a(Error("", "", 2));
        REQUIRE(a.isError());
        REQUIRE(a.getError().line() == 2);

        a = Error("", "", 3);
        REQUIRE(a.getError().line() == 3);
    }
    []() -> Result<int, bool> { return Result<int, bool>(3, true); }();
    []() -> Result<int, bool> { return {3, true}; }();
    []() -> Result<int, bool> { return Error("", "", 1); }();
    {
        auto func = []() -> Result<int, bool> { return Result<int, bool>({3, true}); };
        {
            auto res = func();
            REQUIRE(res.isError() == false);
            REQUIRE(res.get<0>() == 3);
            REQUIRE(res.get<1>() == true);
        }
        auto func_return_func = [&]() -> Result<int, bool> { return func(); };
        auto res = func_return_func();
        REQUIRE(res.isError() == false);
        REQUIRE(res.get<0>() == 3);
        REQUIRE(res.get<1>() == true);
    }
    {
        auto func = []() -> Result<int, bool> { return Result<int, bool>({3, true}); };
        auto res = func();
        REQUIRE(res.isError() == false);
        REQUIRE(res.get<0>() == 3);
        REQUIRE(res.get<1>() == true);
    }
    {
        auto func = []() -> Result<int, bool> {
            Result<int, bool> res({3, true});
            return res;
        };
        auto res = func();
        REQUIRE(res.isError() == false);
        REQUIRE(res.get<0>() == 3);
        REQUIRE(res.get<1>() == true);
    }
    const char errMsg[] = "TestResultErrorMsg";
    {
        auto func = [&]() -> Result<int, bool> { return Error(errMsg, __FILE__, __LINE__); };
        {
            auto res = func();
            REQUIRE(res.isError() == true);
            REQUIRE(res.getError().msg() == std::string(errMsg));
        }
        auto func_return_func = [&]() -> Result<int, bool> { return func(); };
        auto res = func_return_func();
        REQUIRE(res.isError() == true);
        REQUIRE(res.getError().msg() == std::string(errMsg));
    }
    {
        auto func = [&]() -> Result<int, bool> {
            return Result<int, bool>(Error(errMsg, __FILE__, __LINE__));
        };
        auto res = func();
        REQUIRE(res.isError() == true);
    }
}

Result<int, bool> retunIntBoolResultOrError(bool initWithError, bool returnWithError) {
    if (initWithError) {
        Result<int, bool> res(Error("retunIntBoolResultOrError", __FILE__, __LINE__));
        if (!returnWithError)
            res = std::make_tuple(3, true);
        return res;  //RVO
    }
    else {
        Result<int, bool> res{3, true};
        if (returnWithError)
            res = Error("retunIntBoolResultOrError", __FILE__, __LINE__);
        return res;  //RVO
    }
}

TEST_CASE("retunIntBoolResultOrError") {
    {
        auto res = retunIntBoolResultOrError(true, false);
        REQUIRE(res.isError() == false);
        REQUIRE(res.get<0>() == 3);
        REQUIRE(res.get<1>() == true);
    }
    {
        auto res = retunIntBoolResultOrError(false, false);
        REQUIRE(res.isError() == false);
        REQUIRE(res.get<0>() == 3);
        REQUIRE(res.get<1>() == true);
    }
    {
        auto res = retunIntBoolResultOrError(true, true);
        REQUIRE(res.isError() == true);
    }
    {
        auto res = retunIntBoolResultOrError(false, true);
        REQUIRE(res.isError() == true);
    }
}

TEST_CASE("Result: RETURN_IF_ERROR") {
    {
        bool overstepped = false;
        auto func = [&](bool returnWithError) -> Result<> {
            overstepped = false;
            RETURN_IF_ERROR(retunEmptyResultOrError(false, returnWithError));
            overstepped = true;
            return {};
        };
        REQUIRE(func(true).isError() == true);
        REQUIRE(overstepped == false);
        REQUIRE(func(false).isError() == false);
        REQUIRE(overstepped == true);
    }
    {
        bool overstepped = false;
        auto func = [&](bool returnWithError) -> Result<> {
            overstepped = false;
            RETURN_IF_ERROR(retunIntResultOrError(false, returnWithError));
            overstepped = true;
            return {};
        };
        REQUIRE(func(true).isError() == true);
        REQUIRE(overstepped == false);
        REQUIRE(func(false).isError() == false);
        REQUIRE(overstepped == true);
    }
    {
        bool overstepped = false;
        auto func = [&](bool returnWithError) -> Result<> {
            overstepped = false;
            RETURN_IF_ERROR(retunIntBoolResultOrError(false, returnWithError));
            overstepped = true;
            return {};
        };
        REQUIRE(func(true).isError() == true);
        REQUIRE(overstepped == false);
        REQUIRE(func(false).isError() == false);
        REQUIRE(overstepped == true);
    }
}

TEST_CASE("Result: RETURN_OR_CREATE") {
    {
        bool overstepped = false;
        auto func = [&](bool returnWithError) -> Result<> {
            overstepped = false;
            RETURN_OR_CREATE(result, retunIntResultOrError(false, returnWithError));
            REQUIRE(result == 3);
            overstepped = true;
            return {};
        };
        REQUIRE(func(true).isError() == true);
        REQUIRE(overstepped == false);
        REQUIRE(func(false).isError() == false);
        REQUIRE(overstepped == true);
    }
    {
        bool overstepped = false;
        auto func = [&](bool returnWithError) -> Result<int> {
            overstepped = false;
            RETURN_OR_CREATE(result, retunIntResultOrError(false, returnWithError));
            REQUIRE(result == 3);
            overstepped = true;
            return 2;
        };
        REQUIRE(func(true).isError() == true);
        REQUIRE(overstepped == false);
        REQUIRE(func(false).isError() == false);
        REQUIRE(overstepped == true);
    }
}

enum class TErrCode
{
    Err1,
    Err2
};
using TError = SpecError<TErrCode>;

TEST_CASE("SpecResult<TErrCode>") {
    {
        auto func = []() -> SpecResult<TErrCode> { return {}; };
        {
            auto res = func();
            REQUIRE(res.isError() == false);
        }
        auto func_return_func = [&]() -> SpecResult<TErrCode> { return func(); };
        auto res = func_return_func();
        REQUIRE(res.isError() == false);
    }
    {
        auto func = []() -> SpecResult<TErrCode> { return SpecResult<TErrCode>(); };
        auto res = func();
        REQUIRE(res.isError() == false);
    }
    {
        auto func = []() -> SpecResult<TErrCode> {
            SpecResult<TErrCode> res;
            return res;
        };
        auto res = func();
        REQUIRE(res.isError() == false);
    }
    {
        auto func = [&]() -> SpecResult<TErrCode> {
            return TError(TErrCode::Err1, __FILE__, __LINE__);
        };
        {
            auto res = func();
            REQUIRE(res.isError() == true);
            REQUIRE(res.getError().get() == TErrCode::Err1);
        }
        auto func_return_func = [&]() -> SpecResult<TErrCode> { return func(); };
        auto res = func_return_func();
        REQUIRE(res.isError() == true);
        REQUIRE(res.getError().get() == TErrCode::Err1);
    }
    {
        auto func = [&]() -> SpecResult<TErrCode> {
            return SpecResult<TErrCode>(TError(TErrCode::Err1, __FILE__, __LINE__));
        };
        auto res = func();
        REQUIRE(res.isError() == true);
    }
}

SpecResult<TErrCode> retunEmptyResultOrSpecError(bool initWithError, bool returnWithError) {
    if (initWithError) {
        SpecResult<TErrCode> res(TError(TErrCode::Err1, __FILE__, __LINE__));
        if (!returnWithError)
            res = {};
        return res;  //RVO
    }
    else {
        SpecResult<TErrCode> res;
        if (returnWithError)
            res = TError(TErrCode::Err1, __FILE__, __LINE__);
        return res;  //RVO
    }
}

TEST_CASE("retunEmptyResultOrSpecError") {
    {
        auto res = retunEmptyResultOrSpecError(true, false);
        REQUIRE(res.isError() == false);
    }
    {
        auto res = retunEmptyResultOrSpecError(false, false);
        REQUIRE(res.isError() == false);
    }
    {
        auto res = retunEmptyResultOrSpecError(true, true);
        REQUIRE(res.isError() == true);
        REQUIRE(res.getError().get() == TErrCode::Err1);
    }
    {
        auto res = retunEmptyResultOrSpecError(false, true);
        REQUIRE(res.isError() == true);
        REQUIRE(res.getError().get() == TErrCode::Err1);
    }
}

TEST_CASE("SpecResult<TErrCode, int>") {
    {
        auto func = []() -> SpecResult<TErrCode, int> { return 3; };
        {
            auto res = func();
            REQUIRE(res.isError() == false);
            REQUIRE(res.get() == 3);
        }
        auto func_return_func = [&]() -> SpecResult<TErrCode, int> { return func(); };
        auto res = func_return_func();
        REQUIRE(res.isError() == false);
        REQUIRE(res.get() == 3);
    }
    {
        auto func = []() -> SpecResult<TErrCode, int> { return SpecResult<TErrCode, int>(3); };
        auto res = func();
        REQUIRE(res.isError() == false);
        REQUIRE(res.get() == 3);
    }
    {
        auto func = []() -> SpecResult<TErrCode, int> {
            SpecResult<TErrCode, int> res(3);
            return res;
        };
        auto res = func();
        REQUIRE(res.isError() == false);
        REQUIRE(res.get() == 3);
    }
    {
        auto func = [&]() -> SpecResult<TErrCode, int> {
            return TError(TErrCode::Err1, __FILE__, __LINE__);
        };
        {
            auto res = func();
            REQUIRE(res.isError() == true);
            REQUIRE(res.getError().get() == TErrCode::Err1);
        }
        auto func_return_func = [&]() -> SpecResult<TErrCode, int> { return func(); };
        auto res = func_return_func();
        REQUIRE(res.isError() == true);
        REQUIRE(res.getError().get() == TErrCode::Err1);
    }
    {
        auto func = [&]() -> SpecResult<TErrCode, int> {
            return SpecResult<TErrCode, int>(TError(TErrCode::Err1, __FILE__, __LINE__));
        };
        auto res = func();
        REQUIRE(res.isError() == true);
    }
}

SpecResult<TErrCode, int> retunIntResultOrSpecError(bool initWithError, bool returnWithError) {
    if (initWithError) {
        SpecResult<TErrCode, int> res(TError(TErrCode::Err1, __FILE__, __LINE__));
        if (!returnWithError)
            res = 3;
        return res;  //RVO
    }
    else {
        SpecResult<TErrCode, int> res(3);
        if (returnWithError)
            res = TError(TErrCode::Err1, __FILE__, __LINE__);
        return res;  //RVO
    }
}

TEST_CASE("retunIntResultOrSpecError") {
    {
        auto res = retunIntResultOrSpecError(true, false);
        REQUIRE(res.isError() == false);
        REQUIRE(res.get() == 3);
    }
    {
        auto res = retunIntResultOrSpecError(false, false);
        REQUIRE(res.isError() == false);
        REQUIRE(res.get() == 3);
    }
    {
        auto res = retunIntResultOrSpecError(true, true);
        REQUIRE(res.isError() == true);
        REQUIRE(res.getError().get() == TErrCode::Err1);
    }
    {
        auto res = retunIntResultOrSpecError(false, true);
        REQUIRE(res.isError() == true);
        REQUIRE(res.getError().get() == TErrCode::Err1);
    }
}

TEST_CASE("SpecResult<TErrCode,int,bool>") {
    {
        SpecResult<TErrCode, int, bool> a({3, true});
        REQUIRE_FALSE(a.isError());
        REQUIRE(a.get<0>() == 3);
        REQUIRE(a.get<1>() == true);
    }
    {
        SpecResult<TErrCode, int, bool> a(3, true);
        REQUIRE_FALSE(a.isError());
        REQUIRE(a.get<0>() == 3);
        REQUIRE(a.get<1>() == true);
    }
    {
        SpecResult<TErrCode, int, bool> a{3, true};
        REQUIRE_FALSE(a.isError());
        REQUIRE(a.get<0>() == 3);
        REQUIRE(a.get<1>() == true);

        a = std::make_tuple(4, false);
        REQUIRE_FALSE(a.isError());
        REQUIRE(a.get<0>() == 4);
        REQUIRE(a.get<1>() == false);
    }
    {
        SpecResult<TErrCode, int, bool> a{TError(TErrCode::Err1, "", 1)};
        REQUIRE(a.isError());
        REQUIRE(a.getError().line() == 1);
        REQUIRE(a.getError().get() == TErrCode::Err1);
    }
    {
        SpecResult<TErrCode, int, bool> a(TError(TErrCode::Err1, "", 2));
        REQUIRE(a.isError());
        REQUIRE(a.getError().line() == 2);
        REQUIRE(a.getError().get() == TErrCode::Err1);

        a = TError(TErrCode::Err2, "", 3);
        REQUIRE(a.getError().line() == 3);
        REQUIRE(a.getError().get() == TErrCode::Err2);
    }
    []() -> SpecResult<TErrCode, int, bool> { return SpecResult<TErrCode, int, bool>(3, true); }();
    []() -> SpecResult<TErrCode, int, bool> { return {3, true}; }();
    []() -> SpecResult<TErrCode, int, bool> { return TError(TErrCode::Err1, "", 1); }();
    {
        auto func = []() -> SpecResult<TErrCode, int, bool> {
            return SpecResult<TErrCode, int, bool>({3, true});
        };
        {
            auto res = func();
            REQUIRE(res.isError() == false);
            REQUIRE(res.get<0>() == 3);
            REQUIRE(res.get<1>() == true);
        }
        auto func_return_func = [&]() -> SpecResult<TErrCode, int, bool> { return func(); };
        auto res = func_return_func();
        REQUIRE(res.isError() == false);
        REQUIRE(res.get<0>() == 3);
        REQUIRE(res.get<1>() == true);
    }
    {
        auto func = []() -> SpecResult<TErrCode, int, bool> {
            return SpecResult<TErrCode, int, bool>({3, true});
        };
        auto res = func();
        REQUIRE(res.isError() == false);
        REQUIRE(res.get<0>() == 3);
        REQUIRE(res.get<1>() == true);
    }
    {
        auto func = []() -> SpecResult<TErrCode, int, bool> {
            SpecResult<TErrCode, int, bool> res({3, true});
            return res;
        };
        auto res = func();
        REQUIRE(res.isError() == false);
        REQUIRE(res.get<0>() == 3);
        REQUIRE(res.get<1>() == true);
    }
    {
        auto func = [&]() -> SpecResult<TErrCode, int, bool> {
            return TError(TErrCode::Err1, __FILE__, __LINE__);
        };
        {
            auto res = func();
            REQUIRE(res.isError() == true);
            REQUIRE(res.getError().get() == TErrCode::Err1);
        }
        auto func_return_func = [&]() -> SpecResult<TErrCode, int, bool> { return func(); };
        auto res = func_return_func();
        REQUIRE(res.isError() == true);
        REQUIRE(res.getError().get() == TErrCode::Err1);
    }
    {
        auto func = [&]() -> SpecResult<TErrCode, int, bool> {
            return SpecResult<TErrCode, int, bool>(TError(TErrCode::Err1, __FILE__, __LINE__));
        };
        auto res = func();
        REQUIRE(res.isError() == true);
    }
}

SpecResult<TErrCode, int, bool> retunIntBoolResultOrSpecError(bool initWithError,
                                                              bool returnWithError) {
    if (initWithError) {
        SpecResult<TErrCode, int, bool> res(TError(TErrCode::Err1, __FILE__, __LINE__));
        if (!returnWithError)
            res = std::make_tuple(3, true);
        return res;  //RVO
    }
    else {
        SpecResult<TErrCode, int, bool> res{3, true};
        if (returnWithError)
            res = TError(TErrCode::Err1, __FILE__, __LINE__);
        return res;  //RVO
    }
}

TEST_CASE("retunIntBoolResultOrSpecError") {
    {
        auto res = retunIntBoolResultOrSpecError(true, false);
        REQUIRE(res.isError() == false);
        REQUIRE(res.get<0>() == 3);
        REQUIRE(res.get<1>() == true);
    }
    {
        auto res = retunIntBoolResultOrSpecError(false, false);
        REQUIRE(res.isError() == false);
        REQUIRE(res.get<0>() == 3);
        REQUIRE(res.get<1>() == true);
    }
    {
        auto res = retunIntBoolResultOrSpecError(true, true);
        REQUIRE(res.isError() == true);
        REQUIRE(res.getError().get() == TErrCode::Err1);
    }
    {
        auto res = retunIntBoolResultOrSpecError(false, true);
        REQUIRE(res.isError() == true);
        REQUIRE(res.getError().get() == TErrCode::Err1);
    }
}

TEST_CASE("SpecResult: RETURN_IF_ERROR") {
    {
        bool overstepped = false;
        auto func = [&](bool returnWithError) -> SpecResult<TErrCode> {
            overstepped = false;
            RETURN_IF_ERROR(retunEmptyResultOrSpecError(false, returnWithError));
            overstepped = true;
            return {};
        };
        REQUIRE(func(true).isError() == true);
        REQUIRE(overstepped == false);
        REQUIRE(func(false).isError() == false);
        REQUIRE(overstepped == true);
    }
    {
        bool overstepped = false;
        auto func = [&](bool returnWithError) -> SpecResult<TErrCode> {
            overstepped = false;
            RETURN_IF_ERROR(retunIntResultOrSpecError(false, returnWithError));
            overstepped = true;
            return {};
        };
        REQUIRE(func(true).isError() == true);
        REQUIRE(overstepped == false);
        REQUIRE(func(false).isError() == false);
        REQUIRE(overstepped == true);
    }
    {
        bool overstepped = false;
        auto func = [&](bool returnWithError) -> SpecResult<TErrCode> {
            overstepped = false;
            RETURN_IF_ERROR(retunIntBoolResultOrSpecError(false, returnWithError));
            overstepped = true;
            return {};
        };
        REQUIRE(func(true).isError() == true);
        REQUIRE(overstepped == false);
        REQUIRE(func(false).isError() == false);
        REQUIRE(overstepped == true);
    }
}

TEST_CASE("SpecResult: RETURN_OR_CREATE") {
    {
        bool overstepped = false;
        auto func = [&](bool returnWithError) -> SpecResult<TErrCode> {
            overstepped = false;
            RETURN_OR_CREATE(result, retunIntResultOrSpecError(false, returnWithError));
            REQUIRE(result == 3);
            overstepped = true;
            return {};
        };
        REQUIRE(func(true).isError() == true);
        REQUIRE(overstepped == false);
        REQUIRE(func(false).isError() == false);
        REQUIRE(overstepped == true);
    }
    {
        bool overstepped = false;
        auto func = [&](bool returnWithError) -> SpecResult<TErrCode, int> {
            overstepped = false;
            RETURN_OR_CREATE(result, retunIntResultOrSpecError(false, returnWithError));
            REQUIRE(result == 3);
            overstepped = true;
            return 2;
        };
        REQUIRE(func(true).isError() == true);
        REQUIRE(overstepped == false);
        REQUIRE(func(false).isError() == false);
        REQUIRE(overstepped == true);
    }
}

}  // namespace Arrakis::Test