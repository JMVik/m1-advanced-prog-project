#ifndef PROJECT_MAP_HPP
#define PROJECT_MAP_HPP

#include <optional>
#include <unordered_map>

#include "Hex/HexContainer.hpp"
#include "Scenes/SceneObject.hpp"
#include "Managers/SpriteManager.hpp"
#include "Graphics/Color.hpp"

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

    std::optional<HexTile::REF> get_selected_hex() const;

    using SP = std::shared_ptr<Map>;

private:
    static void draw_background();
    void draw_hex(const HexTile& hex) const;
    [[nodiscard]] Vector2f get_hex_center_pixel(const HexTile& hex) const;
    void draw_hex_background(const HexTile& hex, const Vector2f& center_pixel) const;
    void draw_hex_foreground(const HexTile& hex, const Vector2f& center_pixel) const;

    [[nodiscard]] std::optional<HexTile::REF> pixel_to_hex(int x, int y);

    Vector2f m_map_offset{};
    Vector2f m_map_origin{};
    float m_hex_size{ INITIAL_HEX_SIZE };
    HexContainer m_map;
    std::optional<HexTile::REF> m_hovered_hex;
    std::optional<HexTile::REF> m_selected_hex;

    static const std::unordered_map<SpriteName, float> s_sprite_margin;
    static constexpr float INITIAL_HEX_SIZE = 50.0f;
    static constexpr float MAX_HEX_SIZE = 150.0f;
    static constexpr float MIN_HEX_SIZE = 10.0f;
    static constexpr Color BACKGROUND_COLOR { 99, 197, 207, 255 };
};

#endif // PROJECT_MAP_HPP