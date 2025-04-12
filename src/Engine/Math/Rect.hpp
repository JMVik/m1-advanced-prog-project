#ifndef ENGINE_RECT_HPP
#define ENGINE_RECT_HPP

template<typename T>
class Rect
{
public:
    constexpr Rect() = default;
    constexpr Rect(T x, T y, T w, T h) : x(x), y(y), w(w), h(h) {}

    T x{}, y{}, w{}, h{};
};

using Recti = Rect<int>;
using Rectf = Rect<float>;

#endif // ENGINE_RECT_HPP