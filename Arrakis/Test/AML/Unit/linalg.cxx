#define CATCH_CONFIG_MAIN
#include "catch.hpp"
#include "AML/aml.hpp"
#include "glm/glm.hpp"
#include "lingalgvalues.h"

TEST_CASE("Vec3", "[Vec3]" ) {
    std::vector<std::array<float, 3>> floatvalues = generateVec3<float>();
    std::vector<std::array<uint32_t, 3>> uintvalues = generateVec3<uint32_t>();
    std::vector<std::array<int32_t, 3>> intvalues = generateVec3<int32_t>();
    std::vector<std::array<double, 3>> doublevalues = generateVec3<double>();

    std::vector<glm::vec3> glmvec3f;
    std::vector<vec3f> amlvec3f;
    SECTION("Construction") {
        for (const auto& v : floatvalues) {
            glmvec3f.push_back(glm::vec3(v[0], v[1], v[2]));
            vec3f av = vec3f(v[0], v[1], v[2]);
            amlvec3f.push_back(av);

            REQUIRE(av.x == v[0]);
            REQUIRE(av.y == v[1]);
            REQUIRE(av.z == v[2]);
        }
    }
}