#include "catch2/catch.hpp"

#include "Common/Language.h"
#include "Core/Public/Error.h"

namespace Arrakis::Test
{
enum class FooErrorCode
{
    Error1,
    Error2
};

TEST_CASE("Arrakis::Error") {
    Error e("Coyote has catched the Roadrunner!", __FILE__, __LINE__);

    auto ee = ERROR("Using with macro");

    auto eee(ee);

    Error eeee(std::move(ee), __FILE__, __LINE__);

    ARRAKIS_UNUSED(e, ee, eee);
}

TEST_CASE("Arrakis::SpecError<...>") {
    SpecError<FooErrorCode> e(FooErrorCode::Error1, __FILE__, __LINE__);

    REQUIRE(e.is(FooErrorCode::Error1));
    REQUIRE(e.get() == FooErrorCode::Error1);

    REQUIRE(!e.is(FooErrorCode::Error2));
    REQUIRE(e.get() != FooErrorCode::Error2);

    auto ee = SPEC_ERROR(FooErrorCode::Error1);

    REQUIRE(ee.is(FooErrorCode::Error1));
    REQUIRE(ee.get() == FooErrorCode::Error1);

    REQUIRE(!ee.is(FooErrorCode::Error2));
    REQUIRE(ee.get() != FooErrorCode::Error2);

    using FooError = SpecError<FooErrorCode>;

    FooError eee = SPEC_ERROR(FooErrorCode::Error1);

    REQUIRE(eee.is(FooErrorCode::Error1));
    REQUIRE(eee.get() == FooErrorCode::Error1);

    REQUIRE(!eee.is(FooErrorCode::Error2));
    REQUIRE(eee.get() != FooErrorCode::Error2);

    auto eeee(eee);
    FooError eeeee(std::move(eee));
    ARRAKIS_UNUSED(eeee, eeeee);
}

//TODO: test message, file, line, addcoausedby

}  // namespace Arrakis::Test