#pragma once

#include "mat/invmat.hpp"
#include "mat/mat.hpp"
#include "vec/vec.hpp"

namespace AML
{
template <typename Vector, typename Scalar>
Vector lerp(const Vector& aV1, const Vector& aV2, const Scalar& aS) {
    return (aV2 - aV1) * aS + aV1;
}

}  // namespace AML