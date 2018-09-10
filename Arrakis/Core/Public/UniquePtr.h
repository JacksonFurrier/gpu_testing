#pragma once

#include <memory>

namespace Arrakis
{
template <typename T>
using UniquePtr = std::unique_ptr<T>;

template <typename T, typename... Args>
inline UniquePtr<T> makeUnique(Args&&... args) {
    return std::make_unique<T>(std::forward<Args>(args)...);
}

//#include "Common/Language.h"

// template <typename T, typename ParentT = void>
// class UniquePtr
// {
//     ARRAKIS_NOT_COPYABLE(UniquePtr);

//   private:
//     T* mPtr;

//   public:
//     constexpr UniquePtr(std::nullptr_t = nullptr) noexcept mPtr(nullptr) {}

//     explicit UniquePtr(T* ptr) noexcept mPtr(ptr) {}

//     template <typename U,
//               typename = typename std::enable_if<std::is_convertible<U*, T*>::value>::type>
//     UniquePtr(UniquePtr<U>&& other) noexcept mPtr(other.mPtr) {
//         other.release();
//     }

//     ~UniquePtr() { reset(); }

//     bool reset() {
//         if (mPtr != nullptr) {
//             delete mPtr;
//             return true;
//         }
//         else {
//             return false;
//         }
//     }
// };
}  // namespace Arrakis