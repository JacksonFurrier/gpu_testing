#include <array>
#include <cmath>
#include <cstdint>
#include <tuple>
#include <vector>

#include "catch2/catch.hpp"
#include "glm/glm.hpp"

#include "Core/Public/AML/aml.hpp"
#include "Core/Public/Timer.h"

//#define DO_PERFORMANCE_TEST

using namespace AML;

template <typename Type>
using vec3 = vec<Type, 3>;

using vec3f = vec<float, 3>;
using vec3u = vec<uint32_t, 3>;
using vec3i = vec<int32_t, 3>;
using vec3d = vec<double, 3>;

using vec4f = vec<float, 4>;
using vec4u = vec<uint32_t, 4>;
using vec4i = vec<int32_t, 4>;
using vec4d = vec<double, 4>;

bool isZero(double d) {
    double epsilon = 0.000001;
    return abs(d) < epsilon;
}

bool areEqual(double v1, double v2) {
    return isZero(v1 - v2);
}

template <typename Type>
std::vector<std::array<Type, 3>> generateVec3() {
    return {
      {static_cast<Type>(0), static_cast<Type>(0), static_cast<Type>(0)},
      {static_cast<Type>(0), static_cast<Type>(0), static_cast<Type>(1)},
      {static_cast<Type>(0), static_cast<Type>(0), static_cast<Type>(0)},
      {static_cast<Type>(0), static_cast<Type>(1), static_cast<Type>(1)},
      {static_cast<Type>(0), static_cast<Type>(1), static_cast<Type>(0)},
      {static_cast<Type>(1), static_cast<Type>(0), static_cast<Type>(1)},
      {static_cast<Type>(1), static_cast<Type>(0), static_cast<Type>(0)},
      {static_cast<Type>(1), static_cast<Type>(1), static_cast<Type>(1)},
      {static_cast<Type>(1), static_cast<Type>(1), static_cast<Type>(0)},
      {static_cast<Type>(3.14159265), static_cast<Type>(1), static_cast<Type>(0)},
      {static_cast<Type>(1), static_cast<Type>(1), static_cast<Type>(sqrt(2))},
      {static_cast<Type>(-1), static_cast<Type>(-1), static_cast<Type>(-1)},
    };
}

template <typename Type>
std::vector<std::array<Type, 4>> generateVec4() {
    return {
      {static_cast<Type>(0), static_cast<Type>(0), static_cast<Type>(0), static_cast<Type>(0)},
      {static_cast<Type>(0), static_cast<Type>(0), static_cast<Type>(1), static_cast<Type>(0)},
      {static_cast<Type>(0), static_cast<Type>(0), static_cast<Type>(0), static_cast<Type>(0)},
      {static_cast<Type>(0), static_cast<Type>(1), static_cast<Type>(1), static_cast<Type>(0)},
      {static_cast<Type>(0), static_cast<Type>(1), static_cast<Type>(0), static_cast<Type>(0)},
      {static_cast<Type>(1), static_cast<Type>(0), static_cast<Type>(1), static_cast<Type>(0)},
      {static_cast<Type>(1), static_cast<Type>(0), static_cast<Type>(0), static_cast<Type>(0)},
      {static_cast<Type>(1), static_cast<Type>(1), static_cast<Type>(1), static_cast<Type>(0)},
      {static_cast<Type>(1), static_cast<Type>(1), static_cast<Type>(0), static_cast<Type>(0)},
      {static_cast<Type>(3.14159265), static_cast<Type>(1), static_cast<Type>(0),
       static_cast<Type>(0)},
      {static_cast<Type>(1), static_cast<Type>(1), static_cast<Type>(sqrt(2)),
       static_cast<Type>(0)},
      {static_cast<Type>(-1), static_cast<Type>(-1), static_cast<Type>(-1), static_cast<Type>(0)},
      {static_cast<Type>(0), static_cast<Type>(0), static_cast<Type>(0), static_cast<Type>(1)},
      {static_cast<Type>(0), static_cast<Type>(0), static_cast<Type>(1), static_cast<Type>(1)},
      {static_cast<Type>(0), static_cast<Type>(0), static_cast<Type>(0), static_cast<Type>(1)},
      {static_cast<Type>(0), static_cast<Type>(1), static_cast<Type>(1), static_cast<Type>(1)},
      {static_cast<Type>(0), static_cast<Type>(1), static_cast<Type>(0), static_cast<Type>(1)},
      {static_cast<Type>(1), static_cast<Type>(0), static_cast<Type>(1), static_cast<Type>(1)},
      {static_cast<Type>(1), static_cast<Type>(0), static_cast<Type>(0), static_cast<Type>(1)},
      {static_cast<Type>(1), static_cast<Type>(1), static_cast<Type>(1), static_cast<Type>(1)},
      {static_cast<Type>(1), static_cast<Type>(1), static_cast<Type>(0), static_cast<Type>(1)},
      {static_cast<Type>(3.14159265), static_cast<Type>(1), static_cast<Type>(0),
       static_cast<Type>(1)},
      {static_cast<Type>(1), static_cast<Type>(1), static_cast<Type>(sqrt(2)),
       static_cast<Type>(1)},
      {static_cast<Type>(-1), static_cast<Type>(-1), static_cast<Type>(-1), static_cast<Type>(1)},
    };
}

template <typename Type, typename CastTo>
void TestVec3() {
    using vect = vec<Type, 3>;

    std::vector<std::array<Type, 3>> values = generateVec3<Type>();
    REQUIRE(values.size() > 0);
    std::vector<vect> vecs;

    for (const auto& v : values)
        vecs.push_back(vect(v[0], v[1], v[2]));

    SECTION("Construction") {
        for (uint32_t i = 0; i < values.size(); ++i) {
            auto v = values[i];
            vect av = vecs[i];

            REQUIRE(av.x == v[0]);
            REQUIRE(av.y == v[1]);
            REQUIRE(av.z == v[2]);

            vect av2 = vect(v[0]);

            REQUIRE(av2.x == v[0]);
            REQUIRE(av2.y == v[0]);
            REQUIRE(av2.z == v[0]);

            vec3d avd(av);
            REQUIRE(avd.x == static_cast<CastTo>(av.x));
            REQUIRE(avd.y == static_cast<CastTo>(av.y));
            REQUIRE(avd.z == static_cast<CastTo>(av.z));
        }
    }

    SECTION("operator+=") {
        for (uint32_t i = 0; i < values.size(); ++i) {
            vect av = vecs[i];
            auto [x, y, z] = av;
            for (const auto& v : values) {
                x += v[0];
                y += v[1];
                z += v[2];  //+= vec
                av += vect(v[0], v[1], v[2]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);

                x += v[0];
                y += v[0];
                z += v[0];  //+= scalar
                av += v[0];
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);

                x += static_cast<CastTo>(v[0]);
                y += static_cast<CastTo>(v[0]);
                z += static_cast<CastTo>(v[0]);  //+= scalar of different type
                av += static_cast<CastTo>(v[0]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);

                x += static_cast<CastTo>(v[0]);
                y += static_cast<CastTo>(v[1]);
                z += static_cast<CastTo>(v[2]);
                av += vec<CastTo, 3>(v[0], v[1], v[2]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);
            }
        }
    }

    SECTION("operator-=") {
        for (uint32_t i = 0; i < values.size(); ++i) {
            vect av = vecs[i];
            auto [x, y, z] = av;
            for (const auto& v : values) {
                x -= v[0];
                y -= v[1];
                z -= v[2];  //-= vec
                av -= vect(v[0], v[1], v[2]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);

                x -= v[0];
                y -= v[0];
                z -= v[0];  //-= scalar
                av -= v[0];
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);

                x -= static_cast<CastTo>(v[0]);
                y -= static_cast<CastTo>(v[0]);
                z -= static_cast<CastTo>(v[0]);  //-= scalar of different type
                av -= static_cast<CastTo>(v[0]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);

                x -= static_cast<CastTo>(v[0]);
                y -= static_cast<CastTo>(v[1]);
                z -= static_cast<CastTo>(v[2]);
                av -= vec<CastTo, 3>(v[0], v[1], v[2]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);
            }
        }
    }

    SECTION("operator*=") {
        for (uint32_t i = 0; i < values.size(); ++i) {
            vect av = vecs[i];
            auto [x, y, z] = av;
            for (const auto& v : values) {
                x *= v[0];
                y *= v[1];
                z *= v[2];  //*= vec
                av *= vect(v[0], v[1], v[2]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);

                x *= v[0];
                y *= v[0];
                z *= v[0];  //*= scalar
                av *= v[0];
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);

                x *= static_cast<CastTo>(v[0]);
                y *= static_cast<CastTo>(v[0]);
                z *= static_cast<CastTo>(v[0]);  //*= scalar of different type
                av *= static_cast<CastTo>(v[0]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);

                x *= static_cast<CastTo>(v[0]);
                y *= static_cast<CastTo>(v[1]);
                z *= static_cast<CastTo>(v[2]);
                av *= vec<CastTo, 3>(v[0], v[1], v[2]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);
            }
        }
    }

    SECTION("operator/=") {
        for (uint32_t i = 0; i < values.size(); ++i) {
            vect av = vecs[i];
            auto [x, y, z] = av;
            for (const auto& v : values) {
                if (v[0] == 0 || v[1] == 0 || v[2] == 0)
                    continue;
                x /= v[0];
                y /= v[1];
                z /= v[2];  ///= vec
                av /= vect(v[0], v[1], v[2]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);

                x /= v[0];
                y /= v[0];
                z /= v[0];  ///= scalar
                av /= v[0];
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);

                x /= static_cast<CastTo>(v[0]);
                y /= static_cast<CastTo>(v[0]);
                z /= static_cast<CastTo>(v[0]);  ///= scalar of different type
                av /= static_cast<CastTo>(v[0]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);

                x /= static_cast<CastTo>(v[0]);
                y /= static_cast<CastTo>(v[1]);
                z /= static_cast<CastTo>(v[2]);
                av /= vec<CastTo, 3>(v[0], v[1], v[2]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);
            }
        }
    }

    SECTION("operator[]") {
        vect v;
        REQUIRE(&v[0] == &v.x);
        REQUIRE(&v[1] == &v.y);
        REQUIRE(&v[2] == &v.z);

        const vect cv = vect();
        REQUIRE(&cv[0] == &cv.x);
        REQUIRE(&cv[1] == &cv.y);
        REQUIRE(&cv[2] == &cv.z);
    }

    SECTION("operator==") {
        REQUIRE(vect(1, 2, 3) == vect(1, 2, 3));
        REQUIRE(!(vect(2, 2, 3) == vect(1, 2, 3)));
        REQUIRE(vect(1, 1, 1) == static_cast<Type>(1));
        REQUIRE(!(vect(1, 1, 1) == static_cast<Type>(2)));
        REQUIRE(vect(1, 2, 3) == vec<CastTo, 3>(1, 2, 3));

        REQUIRE(!(vect(1, 2, 3) != vect(1, 2, 3)));
        REQUIRE(vect(2, 2, 3) != vect(1, 2, 3));
        REQUIRE(!(vect(1, 1, 1) != 1));
        REQUIRE(vect(1, 1, 1) != 2);
        REQUIRE(!(vect(1, 2, 3) != vec<CastTo, 3>(1, 2, 3)));
    }

    SECTION("dot") {
        for (const auto& v1 : vecs) {
            for (const auto& v2 : vecs) {
                auto d = dot(v1, v2);
                REQUIRE(d == v1.x * v2.x + v1.y * v2.y + v1.z * v2.z);
            }
        }
    }

    SECTION("cross") {
        for (const auto& v1 : vecs) {
            for (const auto& v2 : vecs) {
                auto cr = cross(v1, v2);
                REQUIRE(isZero(dot(cr, v1)));
                REQUIRE(isZero(dot(cr, v2)));
            }
        }
    }

    SECTION("length/distance") {
        for (const auto& v1 : vecs) {
            REQUIRE(isZero(v1.length() - length(v1)));
            REQUIRE(isZero(v1.sqLength() - sqLength(v1)));
            for (const auto& v2 : vecs) {
                vect d = v1 - v2;
                REQUIRE(isZero(d.length() - distance(v1, v2)));
            }
        }
    }

    SECTION("faceforward") {
        for (const auto& N : vecs) {
            for (const auto& I : vecs) {
                auto n2 = faceforward(N, I, N);
                REQUIRE(dot(n2, I) <= 0);
            }
        }
    }

    SECTION("normalize") {
        for (const auto& v : vecs) {
            if (isZero(length(v)))
                continue;
            auto n = normalize(v);
            REQUIRE(isZero(length(n) - 1));
            REQUIRE(isZero(length(v) - dot(v, n)));
        }
    }

    SECTION("reflect") {
        for (const auto& N : vecs) {
            if (isZero(length(N)))
                continue;
            auto nnorm = normalize(N);
            for (const auto& I : vecs) {
                if (isZero(length(I)))
                    continue;
                if (dot(N, I) > 0)
                    continue;
                auto inorm = normalize(I);
                auto r = reflect(inorm, nnorm);
                auto d1 = dot(nnorm, inorm);
                auto d2 = dot(nnorm, r);
                REQUIRE(d2 >= 0);
                REQUIRE(areEqual(d1, -d2));
            }
        }
    }

    SECTION("refract") {
        for (auto N : vecs) {
            if (isZero(length(N)))
                continue;
            auto nnorm = normalize(N);
            for (const auto& I : vecs) {
                if (isZero(length(I)))
                    continue;
                if (dot(N, I) >= 0)
                    N = -N;
                auto inorm = normalize(I);
                auto r1 = refract(inorm, nnorm, static_cast<Type>(1));
                //auto d1 = dot(nnorm, inorm);
                // auto d2 = dot(nnorm,r1);
                REQUIRE(areEqual(length(r1), length(inorm)));
                // REQUIRE(areEqual(-dot(r1, nnorm), d1));
                //TODO it does not work, but cannot debug
            }
        }
    }

    SECTION("Conversion") {
        for (const auto& v : vecs) {
            vec<CastTo, 3> other;
            other = static_cast<vec<CastTo, 3>>(v);
            REQUIRE(other.x == static_cast<CastTo>(v.x));
            REQUIRE(other.y == static_cast<CastTo>(v.y));
            REQUIRE(other.z == static_cast<CastTo>(v.z));
        }
    }
}

TEST_CASE("Vec3", "[Vec3]") {
    TestVec3<float, double>();
    TestVec3<uint32_t, float>();
    TestVec3<int32_t, float>();
    TestVec3<double, double>();
}

template <typename Type, typename CastTo>
void TestVec4() {
    using vec4t = vec<Type, 4>;

    std::vector<std::array<Type, 4>> values = generateVec4<Type>();
    REQUIRE(values.size() > 0);
    std::vector<vec4t> vecs;

    for (const auto& v : values)
        vecs.push_back(vec4t(v[0], v[1], v[2], v[3]));

    SECTION("Construction") {
        for (uint32_t i = 0; i < values.size(); ++i) {
            auto v = values[i];
            vec4t av = vecs[i];

            REQUIRE(av.x == v[0]);
            REQUIRE(av.y == v[1]);
            REQUIRE(av.z == v[2]);
            REQUIRE(av.w == v[3]);

            vec4t av2 = vec4t(v[0]);

            REQUIRE(av2.x == v[0]);
            REQUIRE(av2.y == v[0]);
            REQUIRE(av2.z == v[0]);
            REQUIRE(av2.w == v[0]);

            vec4d avd(av);
            REQUIRE(avd.x == static_cast<CastTo>(av.x));
            REQUIRE(avd.y == static_cast<CastTo>(av.y));
            REQUIRE(avd.z == static_cast<CastTo>(av.z));
            REQUIRE(avd.w == static_cast<CastTo>(av.w));
        }
    }

    SECTION("operator+=") {
        for (uint32_t i = 0; i < values.size(); ++i) {
            vec4t av = vecs[i];
            auto [x, y, z, w] = av;
            for (const auto& v : values) {
                x += v[0];
                y += v[1];
                z += v[2];
                w += v[3];  //+= vec
                av += vec4t(v[0], v[1], v[2], v[3]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);
                REQUIRE(av.w == w);

                x += v[0];
                y += v[0];
                z += v[0];
                w += v[0];  //+= scalar
                av += v[0];
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);
                REQUIRE(av.w == w);

                x += static_cast<CastTo>(v[0]);
                y += static_cast<CastTo>(v[0]);
                z += static_cast<CastTo>(v[0]);
                w += static_cast<CastTo>(v[0]);  //+= scalar of different type
                av += static_cast<CastTo>(v[0]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);
                REQUIRE(av.w == w);

                x += static_cast<CastTo>(v[0]);
                y += static_cast<CastTo>(v[1]);
                z += static_cast<CastTo>(v[2]);
                w += static_cast<CastTo>(v[3]);
                av += vec<CastTo, 4>(v[0], v[1], v[2], v[3]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);
                REQUIRE(av.w == w);
            }
        }
    }

    SECTION("operator-=") {
        for (uint32_t i = 0; i < values.size(); ++i) {
            vec4t av = vecs[i];
            auto [x, y, z, w] = av;
            for (const auto& v : values) {
                x -= v[0];
                y -= v[1];
                z -= v[2];
                w -= v[3];  //-= vec
                av -= vec4t(v[0], v[1], v[2], v[3]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);
                REQUIRE(av.w == w);

                x -= v[0];
                y -= v[0];
                z -= v[0];
                w -= v[0];  //-= scalar
                av -= v[0];
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);
                REQUIRE(av.w == w);

                x -= static_cast<CastTo>(v[0]);
                y -= static_cast<CastTo>(v[0]);
                z -= static_cast<CastTo>(v[0]);
                w -= static_cast<CastTo>(v[0]);  //-= scalar of different type
                av -= static_cast<CastTo>(v[0]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);
                REQUIRE(av.w == w);

                x -= static_cast<CastTo>(v[0]);
                y -= static_cast<CastTo>(v[1]);
                z -= static_cast<CastTo>(v[2]);
                w -= static_cast<CastTo>(v[3]);
                av -= vec<CastTo, 4>(v[0], v[1], v[2], v[3]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);
                REQUIRE(av.w == w);
            }
        }
    }

    SECTION("operator*=") {
        for (uint32_t i = 0; i < values.size(); ++i) {
            vec4t av = vecs[i];
            auto [x, y, z, w] = av;
            for (const auto& v : values) {
                x *= v[0];
                y *= v[1];
                z *= v[2];
                w *= v[3];  //*= vec
                av *= vec4t(v[0], v[1], v[2], v[3]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);
                REQUIRE(av.w == w);

                x *= v[0];
                y *= v[0];
                z *= v[0];
                w *= v[0];  //*= scalar
                av *= v[0];
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);
                REQUIRE(av.w == w);

                x *= static_cast<CastTo>(v[0]);
                y *= static_cast<CastTo>(v[0]);
                z *= static_cast<CastTo>(v[0]);
                w *= static_cast<CastTo>(v[0]);  //*= scalar of different type
                av *= static_cast<CastTo>(v[0]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);
                REQUIRE(av.w == w);

                x *= static_cast<CastTo>(v[0]);
                y *= static_cast<CastTo>(v[1]);
                z *= static_cast<CastTo>(v[2]);
                w *= static_cast<CastTo>(v[3]);
                av *= vec<CastTo, 4>(v[0], v[1], v[2], v[3]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);
                REQUIRE(av.w == w);
            }
        }
    }

    SECTION("operator/=") {
        for (uint32_t i = 0; i < values.size(); ++i) {
            vec4t av = vecs[i];
            auto [x, y, z, w] = av;
            for (const auto& v : values) {
                if (v[0] == 0 || v[1] == 0 || v[2] == 0 || v[3] == 0)
                    continue;
                x /= v[0];
                y /= v[1];
                z /= v[2];
                w /= v[3];  ///= vec
                av /= vec4t(v[0], v[1], v[2], v[3]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);
                REQUIRE(av.w == w);

                x /= v[0];
                y /= v[0];
                z /= v[0];
                w /= v[0];  ///= scalar
                av /= v[0];
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);
                REQUIRE(av.w == w);

                x /= static_cast<CastTo>(v[0]);
                y /= static_cast<CastTo>(v[0]);
                z /= static_cast<CastTo>(v[0]);
                w /= static_cast<CastTo>(v[0]);  ///= scalar of different type
                av /= static_cast<CastTo>(v[0]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);
                REQUIRE(av.w == w);

                x /= static_cast<CastTo>(v[0]);
                y /= static_cast<CastTo>(v[1]);
                z /= static_cast<CastTo>(v[2]);
                w /= static_cast<CastTo>(v[3]);
                av /= vec<CastTo, 4>(v[0], v[1], v[2], v[3]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);
                REQUIRE(av.w == w);
            }
        }
    }

    SECTION("operator[]") {
        vec4t v;
        REQUIRE(&v[0] == &v.x);
        REQUIRE(&v[1] == &v.y);
        REQUIRE(&v[2] == &v.z);
        REQUIRE(&v[3] == &v.w);

        const vec4t cv = vec4t();
        REQUIRE(&cv[0] == &cv.x);
        REQUIRE(&cv[1] == &cv.y);
        REQUIRE(&cv[2] == &cv.z);
        REQUIRE(&cv[3] == &cv.w);
    }

    SECTION("operator==") {
        REQUIRE(vec4t(1, 2, 3, 4) == vec4t(1, 2, 3, 4));
        REQUIRE(!(vec4t(2, 2, 3, 4) == vec4t(1, 2, 3, 4)));
        REQUIRE(vec4t(1, 1, 1, 1) == static_cast<Type>(1));
        REQUIRE(!(vec4t(1, 1, 1, 1) == static_cast<Type>(2)));
        REQUIRE(vec4t(1, 2, 3, 4) == vec<CastTo, 4>(1, 2, 3, 4));

        REQUIRE(!(vec4t(1, 2, 3, 4) != vec4t(1, 2, 3, 4)));
        REQUIRE(vec4t(2, 2, 3, 4) != vec4t(1, 2, 3, 4));
        REQUIRE(!(vec4t(1, 1, 1, 1) != static_cast<Type>(1)));
        REQUIRE(vec4t(1, 1, 1, 1) != static_cast<Type>(2));
        REQUIRE(!(vec4t(1, 2, 3, 4) != vec<CastTo, 4>(1, 2, 3, 4)));
    }

    SECTION("dot") {
        for (const auto& v1 : vecs) {
            for (const auto& v2 : vecs) {
                auto d = dot(v1, v2);
                REQUIRE(d == v1.x * v2.x + v1.y * v2.y + v1.z * v2.z + v1.w * v2.w);
            }
        }
    }

    SECTION("length/distance") {
        for (const auto& v1 : vecs) {
            REQUIRE(isZero(v1.length() - length(v1)));
            REQUIRE(isZero(v1.sqLength() - sqLength(v1)));
            for (const auto& v2 : vecs) {
                vec4t d = v1 - v2;
                REQUIRE(isZero(d.length() - distance(v1, v2)));
            }
        }
    }

    SECTION("normalize") {
        for (const auto& v : vecs) {
            if (isZero(length(v)))
                continue;
            auto n = normalize(v);
            REQUIRE(isZero(length(n) - 1));
            REQUIRE(isZero(length(v) - dot(v, n)));
        }
    }

    SECTION("Conversion") {
        for (const auto& v : vecs) {
            vec<CastTo, 4> other;
            other = static_cast<vec<CastTo, 4>>(v);
            REQUIRE(other.x == static_cast<CastTo>(v.x));
            REQUIRE(other.y == static_cast<CastTo>(v.y));
            REQUIRE(other.z == static_cast<CastTo>(v.z));
            REQUIRE(other.w == static_cast<CastTo>(v.w));
        }
    }
}

TEST_CASE("Vec4", "[Vec4]") {
    TestVec4<float, double>();
    TestVec4<uint32_t, float>();
    TestVec4<int32_t, float>();
    TestVec4<double, double>();
}

template <typename Type, typename CastTo, uint32_t N>
void TestVectorN(const std::vector<double>& testvalues) {
    REQUIRE(testvalues.size() > 0);
    using vecnt = vec<Type, N>;
    using othervecnt = vec<CastTo, N>;
    std::vector<vecnt> vecs;
    uint32_t count = 20;
    for (uint32_t i = 0; i < count; ++i) {
        vecnt v;
        for (uint32_t j = 0; j < N; ++j) {
            v[j] = testvalues[(i * j) % testvalues.size()];
        }
        vecs.push_back(v);
    }
    SECTION("Construction From Different type") {
        for (const auto& itr : vecs) {
            othervecnt o(itr);
            REQUIRE(o == itr);
        }
    }
    SECTION("operations") {
        for (const auto& v1 : vecs) {
            for (const auto& v2 : vecs) {
                vecnt add = v1 + v2;
                vecnt sub = v1 - v2;
                vecnt mul = v1 * v2;
                vecnt div = v1 / v2;
                for (uint32_t i = 0; i < N; ++i) {
                    REQUIRE(add[i] == v1[i] + v2[i]);
                    REQUIRE(sub[i] == v1[i] - v2[i]);
                    REQUIRE(mul[i] == v1[i] * v2[i]);
                    if (v2[i] != 0)
                        REQUIRE(div[i] == v1[i] / v2[i]);
                }
                auto scalar = v2[0];
                add = v1 + scalar;
                sub = v1 - scalar;
                mul = v1 * scalar;
                div = v1 / scalar;
                for (uint32_t i = 0; i < N; ++i) {
                    REQUIRE(add[i] == v1[i] + scalar);
                    REQUIRE(sub[i] == v1[i] - scalar);
                    REQUIRE(mul[i] == v1[i] * scalar);
                    if (scalar != 0)
                        REQUIRE(div[i] == v1[i] / scalar);
                }
            }
        }
    }

    SECTION("dot") {
        for (const auto& v1 : vecs) {
            for (const auto& v2 : vecs) {
                auto d = dot(v1, v2);
                Type d2 = 0;
                for (uint32_t i = 0; i < N; ++i) {
                    d2 += v1[i] * v2[i];
                }
                REQUIRE(d == d2);
            }
        }
    }

    SECTION("length/distance") {
        for (const auto& v1 : vecs) {
            REQUIRE(isZero(v1.length() - length(v1)));
            REQUIRE(isZero(v1.sqLength() - sqLength(v1)));
            for (const auto& v2 : vecs) {
                vecnt d = v1 - v2;
                REQUIRE(isZero(d.length() - distance(v1, v2)));
            }
        }
    }

    SECTION("normalize") {
        for (const auto& v : vecs) {
            if (isZero(length(v)))
                continue;
            auto n = normalize(v);
            REQUIRE(isZero(length(n) - 1));
            REQUIRE(isZero(length(v) - dot(v, n)));
        }
    }
}

TEST_CASE("General vector test", "[VecN]") {
    std::vector<double> testvalues = {1, 2, 0, 3, 4, sqrt(2), 3.14159265, -1, -1000, 1222312};
    TestVectorN<float, double, 2>(testvalues);
    TestVectorN<uint32_t, float, 2>(testvalues);
    TestVectorN<int32_t, float, 2>(testvalues);
    TestVectorN<double, double, 2>(testvalues);

    TestVectorN<float, double, 5>(testvalues);
    TestVectorN<uint32_t, float, 5>(testvalues);
    TestVectorN<int32_t, float, 5>(testvalues);
    TestVectorN<double, double, 5>(testvalues);

    TestVectorN<float, double, 6>(testvalues);
    TestVectorN<uint32_t, float, 6>(testvalues);
    TestVectorN<int32_t, float, 6>(testvalues);
    TestVectorN<double, double, 6>(testvalues);

    TestVectorN<float, double, 8>(testvalues);
    TestVectorN<uint32_t, float, 8>(testvalues);
    TestVectorN<int32_t, float, 8>(testvalues);
    TestVectorN<double, double, 8>(testvalues);

    SECTION("Construction") {
        vec<float, 2> v(1);
        REQUIRE(v[0] == 1);
        REQUIRE(v[1] == 1);
        vec<float, 5> v2(1, 2, 3, 4, 5);
        REQUIRE(v2[0] == 1);
        REQUIRE(v2[1] == 2);
        REQUIRE(v2[2] == 3);
        REQUIRE(v2[3] == 4);
        REQUIRE(v2[4] == 5);
    }
}

template <typename Type, typename Type2, uint32_t m, uint32_t n>
mat<Type, m, n> addMatrices(const mat<Type, m, n>& lhs, const mat<Type2, m, n>& rhs) {
    mat<Type, m, n> ret;
    for (uint32_t i = 0; i < m; ++i) {
        for (uint32_t j = 0; j < n; ++j) {
            ret[i][j] = lhs[i][j] + rhs[i][j];
        }
    }
    return ret;
}

template <typename Type, typename Type2, uint32_t m, uint32_t n>
mat<Type, m, n> subMatrices(const mat<Type, m, n>& lhs, const mat<Type2, m, n>& rhs) {
    mat<Type, m, n> ret;
    for (uint32_t i = 0; i < m; ++i) {
        for (uint32_t j = 0; j < n; ++j) {
            ret[i][j] = lhs[i][j] - rhs[i][j];
        }
    }
    return ret;
}

template <typename Type, typename Type2, uint32_t m, uint32_t n, uint32_t o>
mat<Type, m, o> mulMatrices(const mat<Type, m, n>& lhs, const mat<Type2, n, o>& rhs) {
    mat<Type, m, o> ret;
    for (uint32_t i = 0; i < m; ++i) {
        for (uint32_t j = 0; j < o; ++j) {
            ret[i][j] = 0;
            for (uint32_t k = 0; k < n; ++k) {
                ret[i][j] += lhs[i][k] * rhs[k][j];
            }
        }
    }
    return ret;
}

template <typename Type, typename CastTo>
void TestMat4x4() {
    using mat4x4 = mat<Type, 4, 4>;
    using vec4t = vec<Type, 4>;

    std::vector<std::array<Type, 4>> values = generateVec4<Type>();
    REQUIRE(values.size() > 0);
    std::vector<vec4t> vecs;

    for (const auto& v : values)
        vecs.push_back(vec4t(v[0], v[1], v[2], v[3]));

    std::vector<mat4x4> mats = {mat4x4(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1),
                                mat4x4(1, 0, 0, 1, 0, 1, 0, 1, 0, 0, 1, 1, 0, 0, 0, 1),
                                mat4x4(1, 0, 0, 0, 1, 1, 0, 0, 1, 0, 1, 0, 1, 0, 0, 1),
                                mat4x4(1, 1, 0, 0, 1, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1),
                                mat4x4(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16)};

    SECTION("Construction4x4") {
        mat4x4 I;
        REQUIRE(I[0] == vec<Type, 4>(1, 0, 0, 0));
        REQUIRE(I[1] == vec<Type, 4>(0, 1, 0, 0));
        REQUIRE(I[2] == vec<Type, 4>(0, 0, 1, 0));
        REQUIRE(I[3] == vec<Type, 4>(0, 0, 0, 1));
        mat4x4 A(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16);
        REQUIRE(A[0] == vec<Type, 4>(1, 2, 3, 4));
        REQUIRE(A[1] == vec<Type, 4>(5, 6, 7, 8));
        REQUIRE(A[2] == vec<Type, 4>(9, 10, 11, 12));
        REQUIRE(A[3] == vec<Type, 4>(13, 14, 15, 16));
        auto B = -A;
        REQUIRE(B[0] == vec<Type, 4>(-1, -2, -3, -4));
        REQUIRE(B[1] == vec<Type, 4>(-5, -6, -7, -8));
        REQUIRE(B[2] == vec<Type, 4>(-9, -10, -11, -12));
        REQUIRE(B[3] == vec<Type, 4>(-13, -14, -15, -16));
    }

    SECTION("operator==/!=") {
        for (const auto& mat1 : mats) {
            REQUIRE(mat1 == mat1);
            REQUIRE(!(mat1 != mat1));
            mat<CastTo, 4, 4> other = mat1;
            REQUIRE(mat1 == other);
            for (const auto& mat2 : mats) {
                REQUIRE((&mat1 == &mat2) == (mat1 == mat2));
                REQUIRE((mat1 != mat2) != (mat1 == mat2));
            }
        }
    }

    SECTION("operator+=") {
        for (const auto& mat1 : mats) {
            for (const auto& mat2 : mats) {
                auto tmp = mat1;
                tmp += mat2;
                REQUIRE(tmp == addMatrices(mat1, mat2));

                tmp = mat1;
                mat<CastTo, 4, 4> tmp2 = mat2;
                tmp += tmp2;
                REQUIRE(tmp == addMatrices(mat1, tmp2));
            }
        }
    }

    SECTION("operator-=") {
        for (const auto& mat1 : mats) {
            for (const auto& mat2 : mats) {
                auto tmp = mat1;
                tmp -= mat2;
                REQUIRE(tmp == subMatrices(mat1, mat2));

                tmp = mat1;
                mat<CastTo, 4, 4> tmp2 = mat2;
                tmp -= tmp2;
                REQUIRE(tmp == subMatrices(mat1, tmp2));
            }
        }
    }

    SECTION("operator*=") {
        for (const auto& mat1 : mats) {
            for (const auto& mat2 : mats) {
                auto tmp = mat1;
                tmp *= mat2;
                REQUIRE(tmp == mulMatrices(mat1, mat2));

                tmp = mat1;
                mat<CastTo, 4, 4> tmp2 = mat2;
                tmp *= tmp2;
                REQUIRE(tmp == mulMatrices(mat1, tmp2));

                vec<Type, 4> v = mat2[0];
                vec<Type, 4> v2 = mat1 * v;
                for (uint32_t i = 0; i < 4; ++i) {
                    REQUIRE(v2[i]
                            == v[0] * mat1[i][0] + v[1] * mat1[i][1] + v[2] * mat1[i][2]
                                 + v[3] * mat1[i][3]);
                }
            }
        }
    }

    SECTION("Transpose") {
        mat4x4 A(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16);
        auto B = transpose(A);
        REQUIRE(B[0] == vec<Type, 4>(1, 5, 9, 13));
        REQUIRE(B[1] == vec<Type, 4>(2, 6, 10, 14));
        REQUIRE(B[2] == vec<Type, 4>(3, 7, 11, 15));
        REQUIRE(B[3] == vec<Type, 4>(4, 8, 12, 16));
    }

    SECTION("Determinant") {
        for (const auto& m : mats) {
            glm::mat4 gm(glm::vec4(m[0][0], m[1][0], m[2][0], m[3][0]),
                         glm::vec4(m[0][1], m[1][1], m[2][1], m[3][1]),
                         glm::vec4(m[0][2], m[1][2], m[2][2], m[3][2]),
                         glm::vec4(m[0][3], m[1][3], m[2][3], m[3][3]));
            REQUIRE(determinant(m) == determinant(gm));
        }
    }

    SECTION("Inverse") {
        for (const auto& m : mats) {
            if (determinant(m) == 0)
                continue;  // not invertable
            glm::mat4 gm(glm::vec4(m[0][0], m[1][0], m[2][0], m[3][0]),
                         glm::vec4(m[0][1], m[1][1], m[2][1], m[3][1]),
                         glm::vec4(m[0][2], m[1][2], m[2][2], m[3][2]),
                         glm::vec4(m[0][3], m[1][3], m[2][3], m[3][3]));
            glm::mat4 glminverse = inverse(gm);
            mat4x4 minverse = inverse(m);
            // REQUIRE(determinant(m) == determinant(gm));
            for (uint32_t i = 0; i < 4; ++i) {
                for (uint32_t j = 0; j < 4; ++j) {
                    REQUIRE(isZero(minverse[i][j] - glminverse[j][i]));
                }
            }
        }
    }
}

TEST_CASE("Mat4x4", "[Mat4x4]") {
    TestMat4x4<float, double>();
    TestMat4x4<uint32_t, float>();
    TestMat4x4<int32_t, float>();
    TestMat4x4<double, double>();
}

template <typename Type, typename CastTo, uint32_t M, uint32_t N, uint32_t K>
void TestMatMxN(const std::vector<double>& testvalues) {
    using matmxn = mat<Type, M, N>;
    using matnxm = mat<Type, N, M>;
    using matnxk = mat<Type, N, K>;
    using matmxk = mat<Type, M, K>;
    using othermatmxn = mat<CastTo, M, N>;
    using vecnt = vec<Type, N>;
    using resultvecnt = vec<Type, M>;

    std::vector<matmxn> mats;
    std::vector<matnxk> nkmats;
    std::vector<vecnt> vecs;
    const uint32_t count = 20;
    for (uint32_t i = 0; i < count; ++i) {
        vecnt v;
        for (uint32_t j = 0; j < N; ++j) {
            v[j] = testvalues[(i * j) % testvalues.size()];
        }
        vecs.push_back(v);
    }
    for (uint32_t i = 0; i < count; ++i) {
        matmxn m;
        for (uint32_t j = 0; j < M; ++j) {
            m[j] = vecs[(i * j) % vecs.size()];  // the vecnt is the same as the
                                                 // rowtype of the matrix
        }
        mats.push_back(m);
        matnxk m2;
        for (uint32_t j = 0; j < N; ++j)
            for (uint32_t k = 0; k < K; ++k) {
                m2[j][k] = vecs[(i * k) % vecs.size()]
                               [j];  // the vecnt is the same as the rowtype of the matrix
            }
        nkmats.push_back(m2);
    }
    SECTION("Construction From Different type") {
        for (const auto& itr : mats) {
            othermatmxn o(itr);
            REQUIRE(o == itr);
        }
    }
    SECTION("operations") {
        for (const auto& m1 : mats) {
            for (const auto& m2 : mats) {
                matmxn add = m1 + m2;
                matmxn sub = m1 - m2;
                for (uint32_t i = 0; i < N; ++i)
                    for (uint32_t j = 0; j < M; ++j) {
                        REQUIRE(add[j][i] == m1[j][i] + m2[j][i]);
                        REQUIRE(sub[j][i] == m1[j][i] - m2[j][i]);
                    }
                auto scalar = m2[0][0];
                matmxn mul = m1 * scalar;
                for (uint32_t i = 0; i < N; ++i)
                    for (uint32_t j = 0; j < M; ++j) {
                        REQUIRE(mul[j][i] == m1[j][i] * scalar);
                    }
            }
            for (const auto& nkmat : nkmats) {
                matmxk mul = m1 * nkmat;
                REQUIRE(mulMatrices(m1, nkmat) == mul);
            }
            for (const auto& v : vecs) {
                resultvecnt mul = m1 * v;
                for (uint32_t i = 0; i < M; ++i) {
                    Type sum = 0;
                    for (uint32_t j = 0; j < N; ++j) {
                        sum += m1[i][j] * v[j];
                    }
                    REQUIRE(sum == mul[i]);
                }
            }
        }
    }

    SECTION("transpose") {
        for (const auto& m : mats) {
            matnxm tr = transpose(m);
            for (uint32_t i = 0; i < M; ++i) {
                for (uint32_t j = 0; j < N; ++j) {
                    REQUIRE(m[i][j] == tr[j][i]);
                }
            }
        }
    }
}

TEST_CASE("MatMxN", "[MatMxN]") {
    std::vector<double> testvalues = {1, 2, 0, 3, 4, sqrt(2), 3.14159265, -1, -1000, 1222312};

    TestMatMxN<float, double, 2, 2, 2>(testvalues);
    TestMatMxN<uint32_t, float, 2, 2, 2>(testvalues);
    TestMatMxN<int32_t, float, 2, 2, 2>(testvalues);
    TestMatMxN<double, double, 2, 2, 2>(testvalues);

    TestMatMxN<float, double, 2, 3, 4>(testvalues);
    TestMatMxN<uint32_t, float, 4, 3, 2>(testvalues);
    TestMatMxN<int32_t, float, 3, 3, 3>(testvalues);
    TestMatMxN<double, double, 6, 7, 8>(testvalues);

    TestMatMxN<float, double, 2, 3, 4>(testvalues);

    SECTION("Construction") {
        mat<float, 2, 2> v(1, 2, 3, 4);
        REQUIRE(v[0][0] == 1);
        REQUIRE(v[0][1] == 2);
        REQUIRE(v[1][0] == 3);
        REQUIRE(v[1][1] == 4);
        mat<float, 1, 3> v2(1, 2, 3);
        REQUIRE(v2[0][0] == 1);
        REQUIRE(v2[0][1] == 2);
        REQUIRE(v2[0][2] == 3);

        mat<float, 1, 1> m11(1);
        REQUIRE(m11[0][0] == 1);
        mat<double, 1, 1> m11_2(m11);
        REQUIRE(m11_2[0][0] == 1);
    }
}

template <typename Vec>
void CheckResults(const Vec& v) {
    // for (volatile uint32_t i = 0; i < v.size(); ++i) {
    // volatile uint32_t j = i;
    // REQUIRE(v[i] == v[j]);
    //}
}

#define TEST_OPERATION(name, platform, vectype, input, output, operation)      \
    {                                                                          \
        Timer operationtimer(TimerData(name, platform, {buildtype, vectype})); \
        for (volatile uint32_t i = 0; i < input.size(); ++i) {                 \
            const auto& [a, b] = input[i];                                     \
            output[i] = a operation b;                                         \
        }                                                                      \
    }                                                                          \
    CheckResults(output);

#define TEST_FUNCTION_1ARG(name, platform, vectype, input, output, func, convert) \
    {                                                                             \
        Timer operationtimer(TimerData(name, platform, {buildtype, vectype}));    \
        for (volatile uint32_t i = 0; i < input.size(); ++i) {                    \
            const auto& [a, b] = input[i];                                        \
            output[i] = convert(func(a));                                         \
        }                                                                         \
    }                                                                             \
    CheckResults(output);

#define TEST_FUNCTION_2ARG(name, platform, vectype, input, output, func, convert) \
    {                                                                             \
        Timer operationtimer(TimerData(name, platform, {buildtype, vectype}));    \
        for (volatile uint32_t i = 0; i < input.size(); ++i) {                    \
            const auto& [a, b] = input[i];                                        \
            output[i] = convert(func(a, b));                                      \
        }                                                                         \
    }                                                                             \
    CheckResults(output);

template <typename T>
mat<T, 4, 4> setall(const T& t) {
    mat<T, 4, 4> ret(t, t, t, t, t, t, t, t, t, t, t, t, t, t, t, t);
    return ret;
}

template <typename T>
glm::mat4 glmsetall(const T& t) {
    glm::mat4 ret(t, t, t, t, t, t, t, t, t, t, t, t, t, t, t, t);
    return ret;
}

#ifdef DO_PERFORMANCE_TEST
TEST_CASE("Glm vs AML", "[glmvsaml]") {
    using vec4f = vec<float, 4>;
    using vec3f = vec<float, 3>;
    using mat4f = mat<float, 4, 4>;

    TimeStat timestat("glmvsaml.csv", "glmvsaml_persistent.csv");
    Timer testcase(TimerData("Glm vs AML", "all", {}));
    uint32_t rep = 100;
    std::vector<glm::vec3> glmvec3 = {
      glm::vec3(0, 0, 0),  glm::vec3(1, 0, 0),  glm::vec3(0, 1, 0),      glm::vec3(0, 0, 1),
      glm::vec3(1, 1, 0),  glm::vec3(0, 1, 1),  glm::vec3(1, 1, 1),      glm::vec3(-1, 0, 0),
      glm::vec3(0, -1, 0), glm::vec3(0, 0, -1), glm::vec3(100, 100, 100)};
    std::vector<glm::vec4> glmvec4 = {
      glm::vec4(0, 0, 0, 0),  glm::vec4(1, 0, 0, 0),        glm::vec4(0, 1, 0, 0),
      glm::vec4(0, 0, 1, 0),  glm::vec4(0, 0, 0, 1),        glm::vec4(1, 1, 1, 1),
      glm::vec4(-1, 0, 0, 0), glm::vec4(0, -1, 0, 0),       glm::vec4(0, 0, -1, 0),
      glm::vec4(0, 0, 0, -1), glm::vec4(100, 100, 100, 100)};
    std::vector<vec3f> amlvec3;
    std::vector<vec4f> amlvec4;

    for (const auto& itr : glmvec3)
        amlvec3.push_back(vec3f(itr.x, itr.y, itr.z));
    for (const auto& itr : glmvec4)
        amlvec4.push_back(vec4f(itr.x, itr.y, itr.z, itr.w));

    REQUIRE(glmvec3.size() > 0);
    REQUIRE(glmvec4.size() > 0);
    REQUIRE(amlvec3.size() == glmvec3.size());
    REQUIRE(amlvec4.size() == glmvec4.size());

    std::vector<std::pair<glm::vec3, glm::vec3>> glmvec3_tied;
    std::vector<std::pair<glm::vec4, glm::vec4>> glmvec4_tied;
    std::vector<std::pair<vec3f, vec3f>> amlvec3_tied;
    std::vector<std::pair<vec4f, vec4f>> amlvec4_tied;
    for (uint32_t i = 0; i < 100; ++i) {  // make some more data
        for (const auto& itr : glmvec3)
            for (const auto& itr2 : glmvec3)
                glmvec3_tied.push_back(std::make_pair(itr, itr2));
        for (const auto& itr : glmvec4)
            for (const auto& itr2 : glmvec4)
                glmvec4_tied.push_back(std::make_pair(itr, itr2));
        for (const auto& itr : amlvec3)
            for (const auto& itr2 : amlvec3)
                amlvec3_tied.push_back(std::make_pair(itr, itr2));
        for (const auto& itr : amlvec4)
            for (const auto& itr2 : amlvec4)
                amlvec4_tied.push_back(std::make_pair(itr, itr2));
    }

    REQUIRE(glmvec3_tied.size() > 0);
    REQUIRE(glmvec4_tied.size() > 0);
    REQUIRE(amlvec3_tied.size() > 0);
    REQUIRE(amlvec4_tied.size() > 0);

    std::vector<glm::vec3> glmvec3_res(glmvec3_tied.size());
    std::vector<glm::vec4> glmvec4_res(glmvec4_tied.size());
    std::vector<vec3f> amlvec3_res(amlvec3_tied.size());
    std::vector<vec4f> amlvec4_res(amlvec4_tied.size());

    REQUIRE(glmvec3_tied.size() == glmvec3_res.size());
    REQUIRE(glmvec4_tied.size() == glmvec4_res.size());
    REQUIRE(amlvec3_tied.size() == amlvec3_res.size());
    REQUIRE(amlvec4_tied.size() == amlvec4_res.size());

    std::vector<glm::mat4> glmmat4;
    std::vector<mat4f> amlmat4;

    for (const auto& v1 : glmvec4) {
        for (const auto& v2 : glmvec4) {
            for (const auto& v3 : glmvec4) {
                for (const auto& v4 : glmvec4) {  // hmm, lot of matrices...
                    glmmat4.push_back(
                      glm::mat4(v1, v2, v3, v4));  // These are coloumns, aml stores in rows
                    amlmat4.push_back(mat4f(v1[0], v2[0], v3[0], v4[0], v1[1], v2[1], v3[1], v4[1],
                                            v1[2], v2[2], v3[2], v4[2], v1[3], v2[3], v3[3],
                                            v4[3]));
                }
            }
        }
    }

    REQUIRE(glmmat4.size() > 0);
    REQUIRE(glmmat4.size() == amlmat4.size());

    std::vector<std::pair<glm::mat4, glm::mat4>> glmmat4_tied;
    std::vector<std::pair<mat4f, mat4f>> amlmat4_tied;
    for (uint32_t i = 0; i < 1; ++i) {  // make some more data
        for (const auto& itr : glmmat4)
            // for (const auto& itr2 : glmmat4)
            glmmat4_tied.push_back(std::make_pair(itr, itr));
        for (const auto& itr : amlmat4)
            // for (const auto& itr2 : amlmat4)
            amlmat4_tied.push_back(std::make_pair(itr, itr));
    }

    std::vector<glm::mat4> glmmat4_res(glmmat4_tied.size());
    std::vector<mat4f> amlmat4_res(amlmat4_tied.size());

    REQUIRE(glmmat4_tied.size() == glmmat4_res.size());
    REQUIRE(amlmat4_tied.size() == amlmat4_res.size());

    std::vector<std::pair<glm::mat4, glm::vec4>> glmmat4vec4_tied;
    std::vector<std::pair<mat4f, vec4f>> amlmat4vec4_tied;

    for (const auto& m : glmmat4)
        for (const auto& v : glmvec4)
            glmmat4vec4_tied.push_back(std::make_pair(m, v));
    for (const auto& m : amlmat4)
        for (const auto& v : amlvec4)
            amlmat4vec4_tied.push_back(std::make_pair(m, v));

    REQUIRE(glmmat4vec4_tied.size() == amlmat4vec4_tied.size());

    std::vector<glm::vec4> glmmat4vec4_res(glmmat4vec4_tied.size());
    std::vector<vec4f> amlmat4vec4_res(amlmat4vec4_tied.size());

    std::string buildtype = "error";
#    ifdef DEBUG
    buildtype = "debug";
#    else
    buildtype = "release";
#    endif

    for (volatile uint32_t repindex = 0; repindex < rep; ++repindex) {
        {
            Timer timerall(TimerData("all", "glm", {buildtype, "includes timer creation"}));
            std::string platform = "glm";
            {
                Timer timervec3(
                  TimerData("vec3", platform, {buildtype, "includes timer creation"}));
                std::string vectype = "vec3";
                TEST_OPERATION("+", platform, vectype, glmvec3_tied, glmvec3_res, +);
                TEST_OPERATION("-", platform, vectype, glmvec3_tied, glmvec3_res, -);
                TEST_OPERATION("*", platform, vectype, glmvec3_tied, glmvec3_res, *);
                TEST_OPERATION("/", platform, vectype, glmvec3_tied, glmvec3_res, /);
                TEST_FUNCTION_1ARG("normalize", platform, vectype, glmvec3_tied, glmvec3_res,
                                   normalize, glm::vec3);
                TEST_FUNCTION_2ARG("dot", platform, vectype, glmvec3_tied, glmvec3_res, dot,
                                   glm::vec3);
            }

            {
                Timer timervec4(
                  TimerData("vec4", platform, {buildtype, "includes timer creation"}));
                std::string vectype = "vec4";
                TEST_OPERATION("+", platform, vectype, glmvec4_tied, glmvec4_res, +);
                TEST_OPERATION("-", platform, vectype, glmvec4_tied, glmvec4_res, -);
                TEST_OPERATION("*", platform, vectype, glmvec4_tied, glmvec4_res, *);
                TEST_OPERATION("/", platform, vectype, glmvec4_tied, glmvec4_res, /);
                TEST_FUNCTION_1ARG("normalize", platform, vectype, glmvec4_tied, glmvec4_res,
                                   normalize, glm::vec4);
                TEST_FUNCTION_2ARG("dot", platform, vectype, glmvec4_tied, glmvec4_res, dot,
                                   glm::vec4);
            }

            {
                Timer timervec4(
                  TimerData("mat4", platform, {buildtype, "includes timer creation"}));
                std::string vectype = "mat4";
                TEST_OPERATION("+", platform, vectype, glmmat4_tied, glmmat4_res, +);
                TEST_OPERATION("-", platform, vectype, glmmat4_tied, glmmat4_res, -);
                TEST_OPERATION("*", platform, vectype, glmmat4_tied, glmmat4_res, *);
                TEST_FUNCTION_1ARG("transpose", platform, vectype, glmmat4_tied, glmmat4_res,
                                   transpose, glm::mat4);
                TEST_OPERATION("*vec4", platform, vectype, glmmat4vec4_tied, glmmat4vec4_res, *);
                TEST_FUNCTION_1ARG("determinant", platform, vectype, glmmat4_tied, glmmat4_res,
                                   determinant, glmsetall<float>);
                TEST_FUNCTION_1ARG("inverse", platform, vectype, glmmat4_tied, glmmat4_res, inverse,
                                   glm::mat4);
            }
        }
        {
            Timer timerall(TimerData("all", "aml", {buildtype, "includes timer creation"}));
            std::string platform = "aml";
            {
                Timer timervec3(
                  TimerData("vec3", platform, {buildtype, "includes timer creation"}));
                std::string vectype = "vec3";
                TEST_OPERATION("+", platform, vectype, amlvec3_tied, amlvec3_res, +);
                TEST_OPERATION("-", platform, vectype, amlvec3_tied, amlvec3_res, -);
                TEST_OPERATION("*", platform, vectype, amlvec3_tied, amlvec3_res, *);
                TEST_OPERATION("/", platform, vectype, amlvec3_tied, amlvec3_res, /);
                TEST_FUNCTION_1ARG("normalize", platform, vectype, amlvec3_tied, amlvec3_res,
                                   normalize, vec3f);
                TEST_FUNCTION_2ARG("dot", platform, vectype, amlvec3_tied, amlvec3_res, dot, vec3f);
            }

            {
                Timer timervec4(
                  TimerData("vec4", platform, {buildtype, "includes timer creation"}));
                std::string vectype = "vec4";
                TEST_OPERATION("+", platform, vectype, amlvec4_tied, amlvec4_res, +);
                TEST_OPERATION("-", platform, vectype, amlvec4_tied, amlvec4_res, -);
                TEST_OPERATION("*", platform, vectype, amlvec4_tied, amlvec4_res, *);
                TEST_OPERATION("/", platform, vectype, amlvec4_tied, amlvec4_res, /);
                TEST_FUNCTION_1ARG("normalize", platform, vectype, amlvec4_tied, amlvec4_res,
                                   normalize, vec4f);
                TEST_FUNCTION_2ARG("dot", platform, vectype, amlvec4_tied, amlvec4_res, dot, vec4f);
            }

            {
                Timer timervec4(
                  TimerData("mat4", platform, {buildtype, "includes timer creation"}));
                std::string vectype = "mat4";
                TEST_OPERATION("+", platform, vectype, amlmat4_tied, amlmat4_res, +);
                TEST_OPERATION("-", platform, vectype, amlmat4_tied, amlmat4_res, -);
                TEST_OPERATION("*", platform, vectype, amlmat4_tied, amlmat4_res, *);
                TEST_FUNCTION_1ARG("transpose", platform, vectype, amlmat4_tied, amlmat4_res,
                                   transpose, mat4f);
                TEST_OPERATION("*vec4", platform, vectype, amlmat4vec4_tied, amlmat4vec4_res, *);
                TEST_FUNCTION_1ARG("determinant", platform, vectype, amlmat4_tied, amlmat4_res,
                                   determinant, setall<float>);
                TEST_FUNCTION_1ARG("inverse", platform, vectype, amlmat4_tied, amlmat4_res, inverse,
                                   mat4f);
            }
        }
    }
}
#endif  // DO_PERFORMANCE_TEST