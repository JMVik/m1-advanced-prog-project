#ifndef PROJECT_MAP_HPP
#define PROJECT_MAP_HPP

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

    using SP = std::shared_ptr<Map>;

private:
    Vector2f m_map_offset{};
    float m_map_scale{ 1.0f };
    std::vector<Hex> m_map;
};

#endif // PROJECT_MAP_HPP