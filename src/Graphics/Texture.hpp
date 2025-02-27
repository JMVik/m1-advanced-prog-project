#ifndef PROJECT_TEXTURE_HPP
#define PROJECT_TEXTURE_HPP

#include <memory>

#include "Utils/Sdl.hpp"
#include "Math/Vector2.hpp"

class Texture
{
public:
    explicit Texture(SDL_Texture* texture);
    ~Texture();

    [[nodiscard]] const Vector2i& get_size() const { return m_size; }
    [[nodiscard]] SDL_Texture* get() const { return m_texture; }

    using SP = std::shared_ptr<Texture>;

private:
    SDL_Texture* m_texture;
    Vector2i m_size;
};

#endif // PROJECT_TEXTURE_HPP