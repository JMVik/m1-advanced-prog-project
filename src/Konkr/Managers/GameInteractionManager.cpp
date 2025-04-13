#include "Konkr/Managers/GameInteractionManager.hpp"

#include "Engine/Utils/Logs.hpp"

GameInteractionManager::GameInteractionManager(Map::SP map, GameManager::SP game_manager)
    : m_map(std::move(map)), m_game_manager(std::move(game_manager))
{    
}

void GameInteractionManager::on_mouse_button_down(const Event::MouseButton& event)
{
    if (event.button == Mouse::Left)
        on_left_mouse_button_down(event);
}

void GameInteractionManager::on_mouse_button_up(const Event::MouseButton& event)
{
    if (event.button == Mouse::Left)
        on_left_mouse_button_up(event);
}

void GameInteractionManager::on_mouse_move(const Event::MouseMove& event)
{
    if (dragging && m_decoration_moving != nullptr)
        m_decoration_moving->set_position(event.position.to<float>() - m_decoration_moving->get_size() / 2.0f);
}

void GameInteractionManager::draw()
{
    if (m_decoration_moving != nullptr)
        m_decoration_moving->draw();
}

void GameInteractionManager::on_left_mouse_button_down(const Event::MouseButton& event)
{
    dragging = true;
    std::optional<HexTile::REF> selected_hex = m_map->get_hex_by_screen_coords(event.position);
    if (!selected_hex.has_value())
        return;

    HexTile::REF& hex_ref = selected_hex.value();
    HexTile& hex = hex_ref.get();
    if (hex.has_movable_decoration())
    {
        m_decoration_moving = std::make_shared<DecorationMoving>(hex_ref);
        m_decoration_moving->set_size(m_map->get_decoration_size(hex));
        m_decoration_moving->set_position(event.position.to<float>() - m_decoration_moving->get_size() / 2.0f);
    }
}

void GameInteractionManager::on_left_mouse_button_up(const Event::MouseButton& event)
{
    dragging = false;
    if (m_decoration_moving == nullptr)
        return;

    std::optional<HexTile::REF> selected_hex = m_map->get_hex_by_screen_coords(event.position);
    if (!selected_hex.has_value())
    {
        m_decoration_moving->revert();
        m_decoration_moving = nullptr;
        return;
    }
    // TODO: valider le move

    m_decoration_moving = nullptr;
}
