#ifndef ENGINE_VECTOR3_HPP
#define ENGINE_VECTOR3_HPP

template<typename T>
class Vector3
{
public:
    constexpr Vector3() = default;
    constexpr Vector3(T x, T y, T z);

    T x{};
    T y{};
    T z{};

    constexpr Vector3 operator+(const Vector3& other) const;
    constexpr bool operator==(const Vector3& other) const = default;
};

using Vector3i = Vector3<int>;
using Vector3f = Vector3<float>;

#include "Engine/Math/Vector3.inl"

#endif // ENGINE_VECTOR3_HPP