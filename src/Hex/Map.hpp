#ifndef PROJECT_MAP_HPP
#define PROJECT_MAP_HPP

#include <optional>
#include <set>
#include <unordered_map>

#include "Hex/HexTile.hpp"
#include "Scenes/SceneObject.hpp"
#include "Managers/SpriteManager.hpp"

class Map final : public SceneObject
{
public:
    explicit Map(std::set<HexTile, HexTile::Comparator> map);

    void update() override;
    void draw() override;

    void on_mouse_wheel(const Event::MouseWheel& event) override;
    void on_mouse_move(const Event::MouseMove& event) override;
    void on_mouse_button_down(const Event::MouseButton& event) override;
    void on_key_pressed(const Event::KeyboardButton& event) override;
    void on_window_resize(const Event::WindowResize& event) override;

    std::optional<HexTile> get_selected_hex();

    using SP = std::shared_ptr<Map>;

private:
    void draw_hex(const HexTile& hex) const;
    [[nodiscard]] Vector2f get_hex_center_pixel(const HexTile& hex) const;
    void draw_hex_background(const HexTile& hex, const Vector2f& center_pixel) const;
    void draw_hex_foreground(const HexTile& hex, const Vector2f& center_pixel) const;
    std::optional<size_t> pixel_to_hex(int x, int y) const;

    Vector2f m_map_offset{};
    Vector2f m_map_origin{};
    float m_map_scale{ 1.0f };
    std::set<HexTile, HexTile::Comparator> m_map;

    std::optional<size_t> m_hovered_hex;
    std::optional<size_t> m_selected_hex;

    float HEX_SIZE = 50.0f;
    static const std::unordered_map<SpriteName, float> m_sprite_margin;
};

#endif // PROJECT_MAP_HPP