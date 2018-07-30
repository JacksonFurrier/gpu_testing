#define CATCH_CONFIG_MAIN
#include "catch.hpp"
#include "AML/aml.hpp"
//#include "glm/glm.hpp"
#include <vector>
#include <array>
#include <cmath>
#include <cstdint>
#include <tuple>

#include "AML/aml.hpp"
#include "glm/glm.hpp"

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

bool isZero(double d)
{
    double epsilon = 0.000001;
    return abs(d) < epsilon;
}

bool areEqual(double v1, double v2)
{
    return isZero(v1-v2);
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
        {static_cast<Type>(3.14159265), static_cast<Type>(1), static_cast<Type>(0), static_cast<Type>(0)},
        {static_cast<Type>(1), static_cast<Type>(1), static_cast<Type>(sqrt(2)), static_cast<Type>(0)},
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
        {static_cast<Type>(3.14159265), static_cast<Type>(1), static_cast<Type>(0), static_cast<Type>(1)},
        {static_cast<Type>(1), static_cast<Type>(1), static_cast<Type>(sqrt(2)), static_cast<Type>(1)},
        {static_cast<Type>(-1), static_cast<Type>(-1), static_cast<Type>(-1), static_cast<Type>(1)},
    };
}


template <typename Type, typename CastTo>
void TestVec3()
{

    using vect = vec<Type, 3>;

    std::vector<std::array<Type, 3>> values = generateVec3<Type>();
    REQUIRE(values.size() > 0);
    std::vector<vect> vecs;

    for (const auto& v : values) vecs.push_back(vect(v[0], v[1], v[2]));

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
            auto [x,y,z] = av;
            for (const auto& v : values) {
                x += v[0]; y += v[1]; z += v[2];        //+= vec
                av += vect(v[0], v[1], v[2]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);

                x += v[0]; y += v[0]; z += v[0];        //+= scalar
                av += v[0];
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);

                x += static_cast<CastTo>(v[0]); y += static_cast<CastTo>(v[0]); z += static_cast<CastTo>(v[0]); //+= scalar of different type
                av += static_cast<CastTo>(v[0]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);

                x += static_cast<CastTo>(v[0]); y += static_cast<CastTo>(v[1]); z += static_cast<CastTo>(v[2]);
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
            auto [x,y,z] = av;
            for (const auto& v : values) {
                x -= v[0]; y -= v[1]; z -= v[2];        //-= vec
                av -= vect(v[0], v[1], v[2]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);

                x -= v[0]; y -= v[0]; z -= v[0];        //-= scalar
                av -= v[0];
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);

                x -= static_cast<CastTo>(v[0]); y -= static_cast<CastTo>(v[0]); z -= static_cast<CastTo>(v[0]); //-= scalar of different type
                av -= static_cast<CastTo>(v[0]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);

                x -= static_cast<CastTo>(v[0]); y -= static_cast<CastTo>(v[1]); z -= static_cast<CastTo>(v[2]);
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
            auto [x,y,z] = av;
            for (const auto& v : values) {
                x *= v[0]; y *= v[1]; z *= v[2];        //*= vec
                av *= vect(v[0], v[1], v[2]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);

                x *= v[0]; y *= v[0]; z *= v[0];        //*= scalar
                av *= v[0];
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);

                x *= static_cast<CastTo>(v[0]); y *= static_cast<CastTo>(v[0]); z *= static_cast<CastTo>(v[0]); //*= scalar of different type
                av *= static_cast<CastTo>(v[0]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);

                x *= static_cast<CastTo>(v[0]); y *= static_cast<CastTo>(v[1]); z *= static_cast<CastTo>(v[2]);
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
            auto [x,y,z] = av;
            for (const auto& v : values) {
                if (v[0] == 0 || v[1] == 0 || v[2] == 0) continue;
                x /= v[0]; y /= v[1]; z /= v[2];        ///= vec
                av /= vect(v[0], v[1], v[2]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);

                x /= v[0]; y /= v[0]; z /= v[0];        ///= scalar
                av /= v[0];
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);

                x /= static_cast<CastTo>(v[0]); y /= static_cast<CastTo>(v[0]); z /= static_cast<CastTo>(v[0]); ///= scalar of different type
                av /= static_cast<CastTo>(v[0]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);

                x /= static_cast<CastTo>(v[0]); y /= static_cast<CastTo>(v[1]); z /= static_cast<CastTo>(v[2]);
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
        REQUIRE(vect(1,2,3) == vect(1,2,3));
        REQUIRE(!(vect(2,2,3) == vect(1,2,3)));
        REQUIRE(vect(1,1,1) == 1);
        REQUIRE(!(vect(1,1,1) == 2));
        REQUIRE(vect(1,2,3) == vec<CastTo, 3>(1,2,3));

        REQUIRE(!(vect(1,2,3) != vect(1,2,3)));
        REQUIRE(vect(2,2,3) != vect(1,2,3));
        REQUIRE(!(vect(1,1,1) != 1));
        REQUIRE(vect(1,1,1) != 2);
        REQUIRE(!(vect(1,2,3) != vec<CastTo, 3>(1,2,3)));
    }

    SECTION("dot") {
        for (const auto& v1 : vecs) {
            for (const auto& v2 : vecs) {
                auto d = dot(v1, v2);
                REQUIRE(d == v1.x*v2.x + v1.y*v2.y + v1.z*v2.z);
            }
        }
    }

    SECTION("cross") {
        for (const auto& v1 : vecs) {
            for (const auto& v2 : vecs) {
                auto cr = cross(v1,v2);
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
                vect d = v1-v2;
                REQUIRE(isZero(d.length()-distance(v1,v2)));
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
            if (isZero(length(v))) continue;
            auto n = normalize(v);
            REQUIRE(isZero(length(n)-1));
            REQUIRE(isZero(length(v)-dot(v,n)));
        }
    }

    SECTION("reflect") {
        for (const auto& N : vecs) {
            if (isZero(length(N))) continue;
            auto nnorm = normalize(N);
            for (const auto& I : vecs) {
                if (isZero(length(I))) continue;
                if (dot(N,I) > 0) continue;
                auto inorm = normalize(I);
                auto r = reflect(inorm, nnorm);
                auto d1 = dot(nnorm,inorm);
                auto d2 = dot(nnorm,r);
                REQUIRE(d2>=0);
                REQUIRE(areEqual(d1,-d2));
            }
        }
    }

    SECTION("refract") {
        for (const auto& N : vecs) {
            if (isZero(length(N))) continue;
            auto nnorm = normalize(N);
            for (const auto& I : vecs) {
                if (isZero(length(I))) continue;
                if (dot(N,I) >= 0) continue;
                auto inorm = normalize(I);
                auto r1 = refract(inorm, nnorm, static_cast<Type>(1));
                auto d1 = dot(nnorm,inorm);
                //auto d2 = dot(nnorm,r1);
                REQUIRE(areEqual(length(r1),length(inorm)));
                REQUIRE(areEqual(dot(r1,inorm), 1));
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

TEST_CASE("Vec3", "[Vec3]" ) {
    TestVec3<float,double>();
    TestVec3<uint32_t,float>();
    TestVec3<int32_t,float>();
    TestVec3<double,double>();
}


template <typename Type, typename CastTo>
void TestVec4()
{

    using vec4t = vec<Type, 4>;

    std::vector<std::array<Type, 4>> values = generateVec4<Type>();
    REQUIRE(values.size() > 0);
    std::vector<vec4t> vecs;

    for (const auto& v : values) vecs.push_back(vec4t(v[0], v[1], v[2], v[3]));
    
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
            auto [x,y,z,w] = av;
            for (const auto& v : values) {
                x += v[0]; y += v[1]; z += v[2]; w += v[3];        //+= vec
                av += vec4t(v[0], v[1], v[2], v[3]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);
                REQUIRE(av.w == w);

                x += v[0]; y += v[0]; z += v[0]; w += v[0];        //+= scalar
                av += v[0];
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);
                REQUIRE(av.w == w);

                x += static_cast<CastTo>(v[0]); y += static_cast<CastTo>(v[0]); z += static_cast<CastTo>(v[0]); w += static_cast<CastTo>(v[0]); //+= scalar of different type
                av += static_cast<CastTo>(v[0]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);
                REQUIRE(av.w == w);

                x += static_cast<CastTo>(v[0]); y += static_cast<CastTo>(v[1]); z += static_cast<CastTo>(v[2]);  w += static_cast<CastTo>(v[3]);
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
            auto [x,y,z,w] = av;
            for (const auto& v : values) {
                x -= v[0]; y -= v[1]; z -= v[2]; w -= v[3];        //-= vec
                av -= vec4t(v[0], v[1], v[2], v[3]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);
                REQUIRE(av.w == w);

                x -= v[0]; y -= v[0]; z -= v[0]; w -= v[0];        //-= scalar
                av -= v[0];
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);
                REQUIRE(av.w == w);

                x -= static_cast<CastTo>(v[0]); y -= static_cast<CastTo>(v[0]); z -= static_cast<CastTo>(v[0]); w -= static_cast<CastTo>(v[0]);  //-= scalar of different type
                av -= static_cast<CastTo>(v[0]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);
                REQUIRE(av.w == w);

                x -= static_cast<CastTo>(v[0]); y -= static_cast<CastTo>(v[1]); z -= static_cast<CastTo>(v[2]); w -= static_cast<CastTo>(v[3]);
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
            auto [x,y,z,w] = av;
            for (const auto& v : values) {
                x *= v[0]; y *= v[1]; z *= v[2]; w *= v[3];        //*= vec
                av *= vec4t(v[0], v[1], v[2], v[3]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);
                REQUIRE(av.w == w);

                x *= v[0]; y *= v[0]; z *= v[0]; w *= v[0];        //*= scalar
                av *= v[0];
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);
                REQUIRE(av.w == w);

                x *= static_cast<CastTo>(v[0]); y *= static_cast<CastTo>(v[0]); z *= static_cast<CastTo>(v[0]); w *= static_cast<CastTo>(v[0]); //*= scalar of different type
                av *= static_cast<CastTo>(v[0]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);
                REQUIRE(av.w == w);

                x *= static_cast<CastTo>(v[0]); y *= static_cast<CastTo>(v[1]); z *= static_cast<CastTo>(v[2]); w *= static_cast<CastTo>(v[3]);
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
            auto [x,y,z,w] = av;
            for (const auto& v : values) {
                if (v[0] == 0 || v[1] == 0 || v[2] == 0 || v[3] == 0) continue;
                x /= v[0]; y /= v[1]; z /= v[2]; w /= v[3];        ///= vec
                av /= vec4t(v[0], v[1], v[2], v[3]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);
                REQUIRE(av.w == w);

                x /= v[0]; y /= v[0]; z /= v[0]; w /= v[0];        ///= scalar
                av /= v[0];
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);
                REQUIRE(av.w == w);

                x /= static_cast<CastTo>(v[0]); y /= static_cast<CastTo>(v[0]); z /= static_cast<CastTo>(v[0]); w /= static_cast<CastTo>(v[0]); ///= scalar of different type
                av /= static_cast<CastTo>(v[0]);
                REQUIRE(av.x == x);
                REQUIRE(av.y == y);
                REQUIRE(av.z == z);
                REQUIRE(av.w == w);

                x /= static_cast<CastTo>(v[0]); y /= static_cast<CastTo>(v[1]); z /= static_cast<CastTo>(v[2]); w /= static_cast<CastTo>(v[3]);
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
        REQUIRE(vec4t(1,2,3,4) == vec4t(1,2,3,4));
        REQUIRE(!(vec4t(2,2,3,4) == vec4t(1,2,3,4)));
        REQUIRE(vec4t(1,1,1,1) == 1);
        REQUIRE(!(vec4t(1,1,1,1) == 2));
        REQUIRE(vec4t(1,2,3,4) == vec<CastTo, 4>(1,2,3,4));

        REQUIRE(!(vec4t(1,2,3,4) != vec4t(1,2,3,4)));
        REQUIRE(vec4t(2,2,3,4) != vec4t(1,2,3,4));
        REQUIRE(!(vec4t(1,1,1,1) != 1));
        REQUIRE(vec4t(1,1,1,1) != 2);
        REQUIRE(!(vec4t(1,2,3,4) != vec<CastTo, 4>(1,2,3,4)));
    }

    SECTION("dot") {
        for (const auto& v1 : vecs) {
            for (const auto& v2 : vecs) {
                auto d = dot(v1, v2);
                REQUIRE(d == v1.x*v2.x + v1.y*v2.y + v1.z*v2.z + v1.w*v2.w);
            }
        }
    }

    SECTION("length/distance") {
        for (const auto& v1 : vecs) {
            REQUIRE(isZero(v1.length() - length(v1)));
            REQUIRE(isZero(v1.sqLength() - sqLength(v1)));
            for (const auto& v2 : vecs) {
                vec4t d = v1-v2;
                REQUIRE(isZero(d.length()-distance(v1,v2)));
            }
        }
    }

    SECTION("normalize") {
        for (const auto& v : vecs) {
            if (isZero(length(v))) continue;
            auto n = normalize(v);
            REQUIRE(isZero(length(n)-1));
            REQUIRE(isZero(length(v)-dot(v,n)));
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


TEST_CASE("Vec4", "[Vec4]" ) {
    TestVec4<float,double>();
    TestVec4<uint32_t,float>();
    TestVec4<int32_t,float>();
    TestVec4<double,double>();
}

template <typename Type, typename Type2, uint32_t m, uint32_t n>
mat<Type, m, n> addMatrices(const mat<Type, m, n> &lhs, const mat<Type2, m, n> &rhs)
{
    mat<Type, m, n> ret;
    for (uint32_t i = 0; i < m; ++i) {
        for (uint32_t j = 0; j < n; ++j) {
            ret[i][j] = lhs[i][j] + rhs[i][j];
        }
    }
    return ret;
}

template <typename Type, typename Type2, uint32_t m, uint32_t n>
mat<Type, m, n> subMatrices(const mat<Type, m, n> &lhs, const mat<Type2, m, n> &rhs)
{
    mat<Type, m, n> ret;
    for (uint32_t i = 0; i < m; ++i) {
        for (uint32_t j = 0; j < n; ++j) {
            ret[i][j] = lhs[i][j] - rhs[i][j];
        }
    }
    return ret;
}

template <typename Type, typename Type2, uint32_t m, uint32_t n, uint32_t o>
mat<Type, m, o> mulMatrices(const mat<Type, m, n> &lhs, const mat<Type2, n, o> &rhs)
{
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

    for (const auto& v : values) vecs.push_back(vec4t(v[0], v[1], v[2], v[3]));

    std::vector<mat4x4> mats = {
        mat4x4(
            1, 0, 0, 0,
            0, 1, 0, 0,
            0, 0, 1, 0,
            0, 0, 0, 1
        ),
        mat4x4(
            1, 0, 0, 1,
            0, 1, 0, 1,
            0, 0, 1, 1,
            0, 0, 0, 1
        ),
        mat4x4(
            1, 0, 0, 0,
            1, 1, 0, 0,
            1, 0, 1, 0,
            1, 0, 0, 1
        ),
        mat4x4(
            1, 1, 0, 0,
            1, 1, 0, 0,
            0, 0, 1, 0,
            0, 0, 0, 1
        ),
        mat4x4(
            1, 2, 3, 4,
            5, 6, 7, 8,
            9,10,11,12,
            13,14,15,16
        )
    };


    SECTION("Constructin") {
        mat4x4 I;
        REQUIRE(I[0] == vec<Type,4>(1,0,0,0));
        REQUIRE(I[1] == vec<Type,4>(0,1,0,0));
        REQUIRE(I[2] == vec<Type,4>(0,0,1,0));
        REQUIRE(I[3] == vec<Type,4>(0,0,0,1));
        mat4x4 A(
            1, 2, 3, 4,
            5, 6, 7, 8,
            9,10,11,12,
            13,14,15,16
        );
        REQUIRE(A[0] == vec<Type,4>(1, 2, 3, 4));
        REQUIRE(A[1] == vec<Type,4>(5, 6, 7, 8));
        REQUIRE(A[2] == vec<Type,4>(9,10,11,12));
        REQUIRE(A[3] == vec<Type,4>(13,14,15,16));
        auto B = -A;
        REQUIRE(B[0] == vec<Type,4>(- 1,- 2,- 3,- 4));
        REQUIRE(B[1] == vec<Type,4>(- 5,- 6,- 7,- 8));
        REQUIRE(B[2] == vec<Type,4>(- 9,-10,-11,-12));
        REQUIRE(B[3] == vec<Type,4>(-13,-14,-15,-16));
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
            }
        }
    }

    SECTION("Transpose") {
        mat4x4 A(
            1, 2, 3, 4,
            5, 6, 7, 8,
            9,10,11,12,
            13,14,15,16
        );
        auto B = transpose(A);
        REQUIRE(B[0] == vec<Type,4>(1, 5, 9,13));
        REQUIRE(B[1] == vec<Type,4>(2, 6,10,14));
        REQUIRE(B[2] == vec<Type,4>(3, 7,11,15));
        REQUIRE(B[3] == vec<Type,4>(4, 8,12,16));
    }

    SECTION("Determinant") {
        
    }

    SECTION("Inverse") {
        
    }
}

TEST_CASE("Mat4x4", "[Mat4x4]") {
    TestMat4x4<float,double>();
    TestMat4x4<uint32_t,float>();
    TestMat4x4<int32_t,float>();
    TestMat4x4<double,double>();
}