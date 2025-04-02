#ifndef PROJECT_MAP_HPP
#define PROJECT_MAP_HPP

#include <optional>

#include "Hex/Hex.hpp"
#include "Scenes/SceneObject.hpp"

#include <vector>

class Map final : public SceneObject
{
public:
    explicit Map(int hex_number);

    void update() override;
    void draw() override;

    void on_mouse_wheel(const Event::MouseWheel& event) override;
    void on_mouse_move(const Event::MouseMove& event) override;
    void on_mouse_button_down(const Event::MouseButton&) override;

    std::optional<Hex> get_selected_hex();

    using SP = std::shared_ptr<Map>;

private:
    Vector2f m_map_offset{};
    float m_map_scale{ 1.0f };
    std::vector<Hex> m_map;

    std::optional<size_t> m_hovered_hex;
    std::optional<size_t> m_selected_hex;
    std::optional<size_t> pixel_to_hex(int x, int y) const;
};

#endif // PROJECT_MAP_HPP