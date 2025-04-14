#include "Konkr/Managers/GameInteractionManager.hpp"

#include "Engine/Utils/Logs.hpp"
#include "Konkr/Hex/HexUtils.hpp"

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
    if (dragging && m_decoration_moving_sprite != nullptr)
        m_decoration_moving_sprite->set_position(event.position.to<float>() - m_decoration_moving_sprite->get_size() / 2.0f);
}

void GameInteractionManager::draw()
{
    if (m_decoration_moving_sprite != nullptr)
        m_decoration_moving_sprite->draw();
}

void GameInteractionManager::on_left_mouse_button_down(const Event::MouseButton& event)
{
    dragging = true;
    m_from_hex = m_map->get_hex_by_screen_coords(event.position);
    if (!m_from_hex.has_value())
        return;

    HexTile& from_hex = m_from_hex.value().get();
    if (from_hex.has_movable_decoration())
    {
        m_decoration_moving_sprite = std::make_shared<Sprite>(from_hex.get_sprite_decoration());
        m_decoration_moving_sprite->set_size(m_map->get_decoration_size(from_hex));
        m_decoration_moving_sprite->set_position(event.position.to<float>() - m_decoration_moving_sprite->get_size() / 2.0f);
        from_hex.disable_decoration = true;

        for (HexTile::REF& hex_ref : hex_utils::get_possible_hex_moves(m_map->get_map(), from_hex, 1))
        {
            HexTile& hex = hex_ref.get();
            if (hex.get_player() == 1)
                hex.highlighted = true;
        }
    }
}

void GameInteractionManager::on_left_mouse_button_up(const Event::MouseButton& event)
{
    dragging = false;
    if (m_decoration_moving_sprite == nullptr)
        return;

    m_to_hex = m_map->get_hex_by_screen_coords(event.position);
    if (!m_to_hex.has_value())
    {
        m_from_hex.value().get().disable_decoration = false;
    }
    m_decoration_moving_sprite = nullptr;
    // TODO: valider le move
}
