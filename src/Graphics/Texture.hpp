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
    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;
    Texture(Texture&&) = delete;
    Texture& operator=(Texture&&) = delete;

    [[nodiscard]] const Vector2i& get_size() const { return m_size; }
    void draw(const Vector2i& position, const Vector2i& size) const;
    void draw(const Vector2i& position) const;

    using SP = std::shared_ptr<Texture>;

private:
    SDL_Texture* m_texture;
    Vector2i m_size;
};

#endif // PROJECT_TEXTURE_HPP