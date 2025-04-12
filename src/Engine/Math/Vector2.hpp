#ifndef ENGINE_VECTOR2_HPP
#define ENGINE_VECTOR2_HPP

template<typename T>
class Vector2
{
public:
    Vector2() = default;
    Vector2(T x, T y);
    template <typename U> Vector2(U x, U y);

    T x{};
    T y{};

    template<typename U> [[nodiscard]] Vector2<U> to() const;
    template<typename U> explicit operator Vector2<U>() const;

    Vector2 operator+(const Vector2& other) const;
    Vector2 operator-(const Vector2& other) const;
    Vector2 operator*(T factor) const;
    Vector2 operator/(T factor) const;
    Vector2 operator-(T factor) const;
    Vector2& operator*=(T factor);
};

using Vector2i = Vector2<int>;
using Vector2f = Vector2<float>;

#include "Engine/Math/Vector2.inl"

#endif // ENGINE_VECTOR2_HPP