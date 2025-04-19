#ifndef ENGINE_RESOURCE_MANAGER_HPP
#define ENGINE_RESOURCE_MANAGER_HPP

#include "Engine/Graphics/Texture.hpp"
#include "Engine/Graphics/Font.hpp"

#include <unordered_map>

class ResourceManager
{
public:
    ResourceManager();

    static const Texture::SP& get_sprite(const std::string& name);
    static const Font::SP& get_font(const std::string& name);

    void load_sprites(const Texture::SP& sprite_sheet, const std::unordered_map<std::string, std::pair<Recti, bool>>& sprite_rects);
    void load_font(const std::string& name, const std::string& path);

    using UP = std::unique_ptr<ResourceManager>;

private:
    std::unordered_map<std::string, Texture::SP> m_sprites{};
    std::unordered_map<std::string, Font::SP> m_fonts{};

    static ResourceManager* s_instance;
};

#endif // ENGINE_RESOURCE_MANAGER_HPP