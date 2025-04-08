template<typename T>
Mat2<T>::Mat2(T x1, T y1, T x2, T y2)
    : m_col{ Vector2<T>{x1, y1}, Vector2<T>{x2, y2} }
{
}

template<typename T>
Vector2<T> Mat2<T>::operator*(const Vector2<T>& v) const
{
    return Vector2<T>{ m_col[0].x * v.x + m_col[1].x * v.y, m_col[0].y * v.x + m_col[1].y * v.y };
}