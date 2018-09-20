#include "catch2/catch.hpp"

#include <iostream>

#include "Common/Diagnostic.h"
#include "Common/Language.h"
#include "Core/Public/Result.h"

namespace Arrakis::Test
{
namespace
{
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

template <typename... Args>
Result<Args...> returnWith() {
    return Result<Args...>(Args{}...);
}

template <typename... Args>
Result<Args...> retunWithOrError(bool initWithError, bool returnWithError) {
    if (initWithError) {
        Result<Args...> res(Error("retunWithOrError", __FILE__, __LINE__));
        if (!returnWithError)
            if constexpr (sizeof...(Args) < 2) {
                res = {Args{}...};
            }
        if constexpr (sizeof...(Args) >= 2) {
            res = std::make_tuple(Args{}...);
        }
        return res;
    }
    else {
        Result<Args...> res(Args{}...);
        if (returnWithError)
            res = Error("retunWithOrError", __FILE__, __LINE__);
        return res;
    }
}

}  // namespace

TEST_CASE("Arrakis::Result<What>") {
    {
        auto func = []() -> Result<What> { return What(); };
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
    {
        auto func = []() -> Result<What> { return returnWith<What>(); };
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

TEST_CASE("Result: RETURN") {
    SECTION("Result<>") {
        bool overstepped = false;
        auto func = [&](bool returnWithError) -> Result<> {
            overstepped = false;
            RETURN(retunWithOrError<>(false, returnWithError));
        };
        REQUIRE(func(true).isError() == true);
        REQUIRE(overstepped == false);
    }
    SECTION("Result<What>") {
        bool overstepped = false;
        auto func = [&](bool returnWithError) -> Result<What> {
            overstepped = false;
            RETURN(retunWithOrError<What>(false, returnWithError));
        };
        REQUIRE(func(true).isError() == true);
        REQUIRE(overstepped == false);
    }
    SECTION("Result<What, What>") {
        bool overstepped = false;
        auto func = [&](bool returnWithError) -> Result<What, What> {
            overstepped = false;
            RETURN(retunWithOrError<What, What>(false, returnWithError));
        };
        REQUIRE(func(true).isError() == true);
        REQUIRE(overstepped == false);
    }
}

TEST_CASE("Result: RETURN_IF_ERROR") {
    SECTION("Result<>") {
        bool overstepped = false;
        auto func = [&](bool returnWithError) -> Result<> {
            overstepped = false;
            RETURN_IF_ERROR(retunWithOrError<>(false, returnWithError));
            overstepped = true;
            return {};
        };
        REQUIRE(func(true).isError() == true);
        REQUIRE(overstepped == false);
        REQUIRE(func(false).isError() == false);
        REQUIRE(overstepped == true);
    }
    SECTION("Result<What>") {
        bool overstepped = false;
        auto func = [&](bool returnWithError) -> Result<> {
            overstepped = false;
            RETURN_IF_ERROR(retunWithOrError<What>(false, returnWithError));
            overstepped = true;
            return {};
        };
        REQUIRE(func(true).isError() == true);
        REQUIRE(overstepped == false);
        REQUIRE(func(false).isError() == false);
        REQUIRE(overstepped == true);
    }
    SECTION("Result<What, What>") {
        bool overstepped = false;
        auto func = [&](bool returnWithError) -> Result<> {
            overstepped = false;
            RETURN_IF_ERROR(retunWithOrError<What, What>(false, returnWithError));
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
    SECTION("Result<>") {
        bool overstepped = false;
        auto func = [&](bool returnWithError) -> Result<> {
            overstepped = false;
            RETURN_OR_CREATE(result, retunWithOrError<What>(false, returnWithError));
            REQUIRE_THAT(result.action, Equals({What::Constructed, What::MoveConstructed}));
            overstepped = true;
            return {};
        };
        REQUIRE(func(true).isError() == true);
        REQUIRE(overstepped == false);
        REQUIRE(func(false).isError() == false);
        REQUIRE(overstepped == true);
    }
    SECTION("Result<What>") {
        bool overstepped = false;
        auto func = [&](bool returnWithError) -> Result<What> {
            overstepped = false;
            RETURN_OR_CREATE(result, retunWithOrError<What>(false, returnWithError));
            REQUIRE_THAT(result.action, Equals({What::Constructed, What::MoveConstructed}));
            overstepped = true;
            return What();
        };
        REQUIRE(func(true).isError() == true);
        REQUIRE(overstepped == false);
        REQUIRE(func(false).isError() == false);
        REQUIRE(overstepped == true);
    }
}

//
//enum class TErrCode
//{
//    Err1,
//    Err2
//};
//using TError = SpecError<TErrCode>;
//
//TEST_CASE("SpecResult: RETURN_IF_ERROR") {
//    {
//        bool overstepped = false;
//        auto func = [&](bool returnWithError) -> SpecResult<TErrCode> {
//            overstepped = false;
//            RETURN_IF_ERROR(retunEmptyResultOrSpecError(false, returnWithError));
//            overstepped = true;
//            return {};
//        };
//        REQUIRE(func(true).isError() == true);
//        REQUIRE(overstepped == false);
//        REQUIRE(func(false).isError() == false);
//        REQUIRE(overstepped == true);
//    }
//    {
//        bool overstepped = false;
//        auto func = [&](bool returnWithError) -> SpecResult<TErrCode> {
//            overstepped = false;
//            RETURN_IF_ERROR(retunIntResultOrSpecError(false, returnWithError));
//            overstepped = true;
//            return {};
//        };
//        REQUIRE(func(true).isError() == true);
//        REQUIRE(overstepped == false);
//        REQUIRE(func(false).isError() == false);
//        REQUIRE(overstepped == true);
//    }
//    {
//        bool overstepped = false;
//        auto func = [&](bool returnWithError) -> SpecResult<TErrCode> {
//            overstepped = false;
//            RETURN_IF_ERROR(retunIntBoolResultOrSpecError(false, returnWithError));
//            overstepped = true;
//            return {};
//        };
//        REQUIRE(func(true).isError() == true);
//        REQUIRE(overstepped == false);
//        REQUIRE(func(false).isError() == false);
//        REQUIRE(overstepped == true);
//    }
//}
//
//TEST_CASE("SpecResult: RETURN_OR_CREATE") {
//    {
//        bool overstepped = false;
//        auto func = [&](bool returnWithError) -> SpecResult<TErrCode> {
//            overstepped = false;
//            RETURN_OR_CREATE(result, retunIntResultOrSpecError(false, returnWithError));
//            REQUIRE(result == 3);
//            overstepped = true;
//            return {};
//        };
//        REQUIRE(func(true).isError() == true);
//        REQUIRE(overstepped == false);
//        REQUIRE(func(false).isError() == false);
//        REQUIRE(overstepped == true);
//    }
//    {
//        bool overstepped = false;
//        auto func = [&](bool returnWithError) -> SpecResult<TErrCode, int> {
//            overstepped = false;
//            RETURN_OR_CREATE(result, retunIntResultOrSpecError(false, returnWithError));
//            REQUIRE(result == 3);
//            overstepped = true;
//            return 2;
//        };
//        REQUIRE(func(true).isError() == true);
//        REQUIRE(overstepped == false);
//        REQUIRE(func(false).isError() == false);
//        REQUIRE(overstepped == true);
//    }
//}

}  // namespace Arrakis::Test