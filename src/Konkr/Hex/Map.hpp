#ifndef KONKR_MAP_HPP
#define KONKR_MAP_HPP

#include <optional>

#include "Engine/Scenes/SceneObject.hpp"
#include "Engine/Managers/SpriteManager.hpp"
#include "Konkr/Hex/HexContainer.hpp"
#include "Konkr/Utils/Constants.hpp"

class Map final : public SceneObject
{
public:
    explicit Map(HexContainer map);

    void update() override;
    void draw() override;

    void on_mouse_wheel(const Event::MouseWheel& event) override;
    void on_key_pressed(const Event::KeyboardButton& event) override;
    void on_window_resize(const Event::WindowResize& event) override;

    [[nodiscard]] std::optional<HexTile::REF> get_hex_by_screen_coords(const Vector2i& mouse_pos);
    [[nodiscard]] float get_hex_size() const { return m_hex_size; }
    [[nodiscard]] Vector2f get_decoration_size(const HexTile& hex) const;

    using SP = std::shared_ptr<Map>;

private:
    void draw_hex(const HexTile& hex) const;
    [[nodiscard]] Vector2f get_hex_center_pixel(const HexTile& hex) const;
    void draw_hex_background(const HexTile& hex, const Vector2f& center_pixel) const;
    void draw_hex_foreground(const HexTile& hex, const Vector2f& center_pixel) const;

    HexContainer m_map;
    Vector2f m_map_offset{};
    Vector2f m_map_origin{};
    float m_hex_size{ constants::initial_hex_size };
    Recti m_background_rect{};
};

#endif // KONKR_MAP_HPP