template<typename T>
constexpr Vector3<T>::Vector3(T x, T y, T z)
    : x(x), y(y), z(z)
{
}

template<typename T>
constexpr Vector3<T> Vector3<T>::operator+(const Vector3& other) const
{
    return { x + other.x, y + other.y, z + other.z };
}