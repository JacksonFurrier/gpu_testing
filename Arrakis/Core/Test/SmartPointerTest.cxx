#include "catch2/catch.hpp"

#include "Core/Public/SharedPtr.h"
#include "Core/Public/UniquePtr.h"

namespace Arrakis::Test
{
TEST_CASE("makeUnique") {
    auto i = makeUnique<int>(0);
}

TEST_CASE("makeShared") {
    auto i = makeShared<int>(0);
}
}  // namespace Arrakis