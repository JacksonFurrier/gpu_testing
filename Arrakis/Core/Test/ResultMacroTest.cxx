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
Result<Args...> returnResultOrError(bool returnWithError) {
    Result<Args...> res(Args{}...);
    if (returnWithError)
        res = Error("returnResultOrError", __FILE__, __LINE__);
    return res;
}

enum class Err
{
    Err1,
    Err2
};

template <typename... Args>
SpecResult<Err, Args...> returnSpecResultOrError(bool returnWithError) {
    SpecResult<Err, Args...> res(Args{}...);
    if (returnWithError)
        res = SpecError<Err>(Err::Err1, __FILE__, __LINE__);
    return res;
}

}  // namespace

TEST_CASE("Result<What>") {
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
        auto func = []() -> Result<What> { return returnResultOrError<What>(false); };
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

TEST_CASE("SpecResult<Err, What>") {
    {
        auto func = []() -> SpecResult<Err, What> { return What(); };
        {
            auto res = func();
            REQUIRE(res.isError() == false);
            REQUIRE_THAT(res.get().action, Equals({What::Constructed, What::MoveConstructed}));
        }
        auto func_return_func = [&]() -> SpecResult<Err, What> { return func(); };
        auto res = func_return_func();
        REQUIRE(res.isError() == false);
        REQUIRE_THAT(res.get().action, Equals({What::Constructed, What::MoveConstructed}));
    }
    {
        auto func = []() -> SpecResult<Err, What> { return returnSpecResultOrError<What>(false); };
        {
            auto res = func();
            REQUIRE(res.isError() == false);
            REQUIRE_THAT(res.get().action, Equals({What::Constructed, What::MoveConstructed}));
        }
        auto func_return_func = [&]() -> SpecResult<Err, What> { return func(); };
        auto res = func_return_func();
        REQUIRE(res.isError() == false);
        REQUIRE_THAT(res.get().action, Equals({What::Constructed, What::MoveConstructed}));
    }
}

TEST_CASE("Macro RETURN") {
    SECTION("Result<>") {
        auto func = [&](bool returnWithError) -> Result<> {
            RETURN(returnResultOrError(returnWithError));
        };
        SECTION("returnWithError") { CHECK(func(true).isError() == true); }
        SECTION("!returnWithError") { CHECK(func(false).isError() == false); }
    }
    SECTION("SpecResult<Err>") {
        auto func = [&](bool returnWithError) -> SpecResult<Err> {
            RETURN(returnSpecResultOrError(returnWithError));
        };
        SECTION("returnWithError") { CHECK(func(true).isError() == true); }
        SECTION("!returnWithError") { CHECK(func(false).isError() == false); }
    }
    SECTION("Result<What>") {
        auto func = [&](bool returnWithError) -> Result<What> {
            RETURN(returnResultOrError<What>(returnWithError));
        };
        SECTION("returnWithError") { CHECK(func(true).isError() == true); }
        SECTION("!returnWithError") {
            auto res = func(false);
            REQUIRE_FALSE(res.isError());
            CHECK_THAT(res.get().action,
                       Equals({What::Constructed, What::MoveConstructed, What::MoveConstructed}));
        }
    }
    SECTION("SpecResult<Err, What>") {
        auto func = [&](bool returnWithError) -> SpecResult<Err, What> {
            RETURN(returnSpecResultOrError<What>(returnWithError));
        };
        SECTION("returnWithError") { CHECK(func(true).isError() == true); }
        SECTION("!returnWithError") {
            auto res = func(false);
            REQUIRE_FALSE(res.isError());
            CHECK_THAT(res.get().action,
                       Equals({What::Constructed, What::MoveConstructed, What::MoveConstructed}));
        }
    }
    SECTION("Result<What, What>") {
        auto func = [&](bool returnWithError) -> Result<What, What> {
            RETURN(returnResultOrError<What, What>(returnWithError));
        };
        SECTION("returnWithError") { CHECK(func(true).isError() == true); }
        SECTION("!returnWithError") {
            auto res = func(false);
            REQUIRE_FALSE(res.isError());
            CHECK_THAT(res.get<0>().action,
                       Equals({What::Constructed, What::MoveConstructed, What::MoveConstructed}));
            CHECK_THAT(res.get<1>().action,
                       Equals({What::Constructed, What::MoveConstructed, What::MoveConstructed}));
        }
    }
    SECTION("SpecResult<Err, What, What>") {
        auto func = [&](bool returnWithError) -> SpecResult<Err, What, What> {
            RETURN(returnSpecResultOrError<What, What>(returnWithError));
        };
        SECTION("returnWithError") { CHECK(func(true).isError() == true); }
        SECTION("!returnWithError") {
            auto res = func(false);
            REQUIRE_FALSE(res.isError());
            CHECK_THAT(res.get<0>().action,
                       Equals({What::Constructed, What::MoveConstructed, What::MoveConstructed}));
            CHECK_THAT(res.get<1>().action,
                       Equals({What::Constructed, What::MoveConstructed, What::MoveConstructed}));
        }
    }
}

TEST_CASE("Macro RETURN_IF_ERROR") {
    SECTION("Result<>") {
        bool overstepped = false;
        auto func = [&](bool returnWithError) -> Result<> {
            overstepped = false;
            RETURN_IF_ERROR(returnResultOrError(returnWithError));
            overstepped = true;
            return {};
        };
        SECTION("returnWithError") {
            CHECK(func(true).isError() == true);
            CHECK(overstepped == false);
        }
        SECTION("!returnWithError") {
            REQUIRE_FALSE(func(false).isError());
            REQUIRE(overstepped == true);
        }
    }
    SECTION("SpecResult<Err>") {
        bool overstepped = false;
        auto func = [&](bool returnWithError) -> SpecResult<Err> {
            overstepped = false;
            RETURN_IF_ERROR(returnSpecResultOrError(returnWithError));
            overstepped = true;
            return {};
        };
        SECTION("returnWithError") {
            CHECK(func(true).isError() == true);
            CHECK(overstepped == false);
        }
        SECTION("!returnWithError") {
            REQUIRE_FALSE(func(false).isError());
            REQUIRE(overstepped == true);
        }
    }
    SECTION("Result<What>") {
        bool overstepped = false;
        auto func = [&](bool returnWithError) -> Result<> {
            overstepped = false;
            RETURN_IF_ERROR(returnResultOrError<What>(returnWithError));
            overstepped = true;
            return {};
        };
        SECTION("returnWithError") {
            CHECK(func(true).isError() == true);
            CHECK(overstepped == false);
        }
        SECTION("!returnWithError") {
            REQUIRE_FALSE(func(false).isError());
            REQUIRE(overstepped == true);
        }
    }
    SECTION("SpecResult<Err, What>") {
        bool overstepped = false;
        auto func = [&](bool returnWithError) -> SpecResult<Err> {
            overstepped = false;
            RETURN_IF_ERROR(returnSpecResultOrError<What>(returnWithError));
            overstepped = true;
            return {};
        };
        SECTION("returnWithError") {
            CHECK(func(true).isError() == true);
            CHECK(overstepped == false);
        }
        SECTION("!returnWithError") {
            REQUIRE_FALSE(func(false).isError());
            REQUIRE(overstepped == true);
        }
    }
    SECTION("Result<What, What>") {
        bool overstepped = false;
        auto func = [&](bool returnWithError) -> Result<> {
            overstepped = false;
            RETURN_IF_ERROR(returnResultOrError<What, What>(returnWithError));
            overstepped = true;
            return {};
        };
        SECTION("returnWithError") {
            CHECK(func(true).isError() == true);
            CHECK(overstepped == false);
        }
        SECTION("!returnWithError") {
            REQUIRE_FALSE(func(false).isError());
            REQUIRE(overstepped == true);
        }
    }
    SECTION("SpecResult<Err, What, What>") {
        bool overstepped = false;
        auto func = [&](bool returnWithError) -> SpecResult<Err> {
            overstepped = false;
            RETURN_IF_ERROR(returnSpecResultOrError<What, What>(returnWithError));
            overstepped = true;
            return {};
        };
        SECTION("returnWithError") {
            CHECK(func(true).isError() == true);
            CHECK(overstepped == false);
        }
        SECTION("!returnWithError") {
            REQUIRE_FALSE(func(false).isError());
            REQUIRE(overstepped == true);
        }
    }
}

TEST_CASE("Macro RETURN_OR_CREATE") {
    SECTION("Result<What>") {
        bool overstepped = false;
        auto func = [&](bool returnWithError) -> Result<> {
            overstepped = false;
            RETURN_OR_CREATE(result, returnResultOrError<What>(returnWithError));
            REQUIRE_THAT(result.action, Equals({What::Constructed, What::MoveConstructed}));
            overstepped = true;
            return {};
        };
        SECTION("returnWithError") {
            CHECK(func(true).isError());
            CHECK_FALSE(overstepped);
        }
        SECTION("!returnWithError") {
            CHECK_FALSE(func(false).isError());
            CHECK(overstepped);
        }
    }
    SECTION("SpecResult<Err, What>") {
        bool overstepped = false;
        auto func = [&](bool returnWithError) -> SpecResult<Err> {
            overstepped = false;
            RETURN_OR_CREATE(result, returnSpecResultOrError<What>(returnWithError));
            REQUIRE_THAT(result.action, Equals({What::Constructed, What::MoveConstructed}));
            overstepped = true;
            return {};
        };
        SECTION("returnWithError") {
            CHECK(func(true).isError());
            CHECK_FALSE(overstepped);
        }
        SECTION("!returnWithError") {
            CHECK_FALSE(func(false).isError());
            CHECK(overstepped);
        }
    }
    SECTION("Result<What, What>") {
        bool overstepped = false;
        auto func = [&](bool returnWithError) -> Result<What> {
            overstepped = false;
            RETURN_OR_CREATE(result, returnResultOrError<What>(returnWithError));
            REQUIRE_THAT(result.action, Equals({What::Constructed, What::MoveConstructed}));
            overstepped = true;
            return What();
        };
        SECTION("returnWithError") {
            CHECK(func(true).isError());
            CHECK_FALSE(overstepped);
        }
        SECTION("!returnWithError") {
            CHECK_FALSE(func(false).isError());
            CHECK(overstepped);
        }
    }
    SECTION("SpecResult<Err, What, What>") {
        bool overstepped = false;
        auto func = [&](bool returnWithError) -> SpecResult<Err, What> {
            overstepped = false;
            RETURN_OR_CREATE(result, returnSpecResultOrError<What>(returnWithError));
            REQUIRE_THAT(result.action, Equals({What::Constructed, What::MoveConstructed}));
            overstepped = true;
            return What();
        };
        SECTION("returnWithError") {
            CHECK(func(true).isError());
            CHECK_FALSE(overstepped);
        }
        SECTION("!returnWithError") {
            CHECK_FALSE(func(false).isError());
            CHECK(overstepped);
        }
    }
}

TEST_CASE("HANDLE_IF_ERROR") {
    SECTION("Result<>") {
        auto func = [&](bool returnWithError) -> Result<> {
            return returnResultOrError(returnWithError);
        };
        SECTION("isError") {
            bool isHandled = false;
            HANDLE_IF_ERROR(error, func(true)) {
                ARRAKIS_UNUSED(error);
                isHandled = true;
            }
            CHECK(isHandled);
        }
        SECTION("!isError") {
            bool isHandled = false;
            HANDLE_IF_ERROR(error, func(false)) {
                ARRAKIS_UNUSED(error);
                isHandled = true;
            }
            CHECK_FALSE(isHandled);
        }
    }
    SECTION("SpecResult<Err>") {
        auto func = [&](bool returnWithError) -> SpecResult<Err> {
            return returnSpecResultOrError(returnWithError);
        };
        SECTION("isError") {
            bool isHandled = false;
            HANDLE_IF_ERROR(error, func(true)) {
                ARRAKIS_UNUSED(error);
                isHandled = true;
            }
            CHECK(isHandled);
        }
        SECTION("!isError") {
            bool isHandled = false;
            HANDLE_IF_ERROR(error, func(false)) {
                ARRAKIS_UNUSED(error);
                isHandled = true;
            }
            CHECK_FALSE(isHandled);
        }
    }
}

}  // namespace Arrakis::Test