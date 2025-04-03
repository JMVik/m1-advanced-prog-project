template<typename T>
Vector2<T>::Vector2(T x, T y)
    : x(x), y(y)
{
}

template <typename T>
Vector2<T> Vector2<T>::operator+(const Vector2& other) const
{
    return { x + other.x, y + other.y };
}

template <typename T>
Vector2<T> Vector2<T>::operator-(const Vector2& other) const
{
    return { x - other.x, y - other.y };
}

template <typename T>
Vector2<T> Vector2<T>::operator*(T factor) const
{
    return { x * factor, y * factor };
}

template <typename T>
Vector2<T> Vector2<T>::operator/(T factor) const
{
    return { x / factor, y / factor };
}