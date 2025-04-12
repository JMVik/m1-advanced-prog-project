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
    void on_mouse_move(const Event::MouseMove& event) override;
    void on_mouse_button_down(const Event::MouseButton& event) override;
    void on_key_pressed(const Event::KeyboardButton& event) override;
    void on_window_resize(const Event::WindowResize& event) override;

    [[nodiscard]] std::optional<HexTile::REF> get_selected_hex() const;

    using SP = std::shared_ptr<Map>;

private:
    void draw_hex(const HexTile& hex) const;
    [[nodiscard]] Vector2f get_hex_center_pixel(const HexTile& hex) const;
    void draw_hex_background(const HexTile& hex, const Vector2f& center_pixel) const;
    void draw_hex_foreground(const HexTile& hex, const Vector2f& center_pixel) const;

    [[nodiscard]] std::optional<HexTile::REF> pixel_to_hex(int x, int y);

    HexContainer m_map;
    Vector2f m_map_offset{};
    Vector2f m_map_origin{};
    float m_hex_size{ constants::initial_hex_size };
    Recti m_background_rect{};
    std::optional<HexTile::REF> m_hovered_hex;
    std::optional<HexTile::REF> m_selected_hex;
};

#endif // KONKR_MAP_HPP