#ifndef PROJECT_MAT2_HPP
#define PROJECT_MAT2_HPP

#include <array>
#include "Math/Vector2.hpp"

template<typename T>
class Mat2
{
public:
    Mat2() = default;
    Mat2(T x1, T y1, T x2, T y2);

    Vector2<T>& operator[](const int index) { return m_col[index]; }
    Vector2<T> operator*(const Vector2<T>& v) const;

private:
    std::array<Vector2<T>, 2> m_col;
};

using Mat2i = Mat2<int>;
using Mat2f = Mat2<float>;

#include "Math/Mat2.inl"

#endif // PROJECT_VECTOR2_HPP