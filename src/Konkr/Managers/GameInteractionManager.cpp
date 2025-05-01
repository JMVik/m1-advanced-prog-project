#include <utility>

#include "Konkr/Managers/GameInteractionManager.hpp"

#include "Engine/Graphics/Cursor.hpp"
#include "Engine/Managers/ResourceManager.hpp"
#include "Engine/Utils/Logs.hpp"
#include "Engine/Utils/Utils.hpp"
#include "Konkr/Models/Buildings/Tower.hpp"
#include "Konkr/Models/Units/Knight.hpp"
#include "Konkr/Models/Units/Soldier.hpp"
#include "Konkr/Models/Units/Villager.hpp"

GameInteractionManager::GameInteractionManager(Map::SP map, GameManager::SP game_manager)
    : m_map(std::move(map)), m_game_manager(std::move(game_manager))
{
}

void GameInteractionManager::set_player_ui(PlayerInfoWidget::SP player_ui)
{
    m_player_ui = std::move(player_ui);
    if (m_player_ui)
    {
        m_player_ui->set_on_unit_selected_callback([this](const EntityType unit_type) {
            handle_unit_selection(unit_type);
        });
        m_player_ui->end_turn_callback([this] {
            m_game_manager->end_turn();
        });
    }
}

void GameInteractionManager::handle_unit_selection(const EntityType unit_type)
{
    if (unit_type == EntityType::Unknown)
        return;

    m_selected_unit_type = unit_type;
    Entity::SP temp_entity = nullptr;

    dragging = true;

    SpriteType sprite_type = SpriteType::None;

    switch (m_selected_unit_type)
    {
        case EntityType::Villager:
            sprite_type = SpriteType::Villager;
            temp_entity = std::make_shared<Villager>(m_game_manager->get_current_player());
            break;
        case EntityType::Soldier:
            sprite_type = SpriteType::Soldier;
            temp_entity = std::make_shared<Soldier>(m_game_manager->get_current_player());
            break;
        case EntityType::Knight:
            sprite_type = SpriteType::Knight;
            temp_entity = std::make_shared<Knight>(m_game_manager->get_current_player());
            break;
        case EntityType::Tower:
            sprite_type = SpriteType::Tower1;
            temp_entity = std::make_shared<Tower>(m_game_manager->get_current_player());
            break;
    }

    m_decoration_moving_sprite = std::make_shared<Sprite>(ResourceManager::get_sprite(sprite_names::from_sprite_type(sprite_type)));
    m_decoration_moving_sprite->set_size({ 40.0f, 50.0f});
    m_decoration_moving_sprite->set_position(Mouse::get_position().cast<float>() - m_decoration_moving_sprite->get_size() / 2.0f);

    for (HexTile::REF& hex_ref : m_possible_hex_moves)
        hex_ref.get().highlighted = false;
    m_possible_hex_moves.clear();

    m_possible_hex_moves = m_game_manager->get_possible_hex_moves(temp_entity, std::nullopt);
    for (HexTile::REF& hex_ref : m_possible_hex_moves)
        hex_ref.get().highlighted = true;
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
    else if (event.button == Mouse::Right)
        on_right_mouse_button_up(event);
}

void GameInteractionManager::on_mouse_move(const Event::MouseMove& event)
{
    if (dragging && m_decoration_moving_sprite != nullptr)
        m_decoration_moving_sprite->set_position(event.position.cast<float>() - m_decoration_moving_sprite->get_size() / 2.0f);
    else
    {
        const std::optional<HexTile::REF> hex = m_map->get_hex_by_screen_coords(event.position);
        if (hex.has_value() && hex.value().get().has_movable_decoration())
            Cursor::set_active_cursor(Cursor::Type::Clickable);
    }
}

void GameInteractionManager::draw()
{
    if (m_decoration_moving_sprite != nullptr)
        m_decoration_moving_sprite->draw();
}

void GameInteractionManager::on_left_mouse_button_down(const Event::MouseButton& event)
{
    if (m_selected_unit_type != EntityType::Unknown)
    {
        m_to_hex = m_map->get_hex_by_screen_coords(event.position);
        if (m_to_hex.has_value() && engine_utils::contains(m_possible_hex_moves, [this](const HexTile::REF& hex_ref) { return m_to_hex.value().get() == hex_ref.get(); }))
        {
            m_game_manager->place_unit(m_to_hex.value().get(), m_selected_unit_type);
            m_selected_unit_type = EntityType::Unknown;
            m_decoration_moving_sprite = nullptr;
            for (HexTile::REF& hex_ref : m_possible_hex_moves)
                hex_ref.get().highlighted = false;
        }
        return;
    }

    m_from_hex = m_map->get_hex_by_screen_coords(event.position);
    if (!m_from_hex.has_value())
        return;

    HexTile& from_hex = m_from_hex.value().get();
    if (!m_game_manager->can_move_decoration(from_hex))
        return;

    dragging = true;
    m_decoration_moving_sprite = std::make_shared<Sprite>(from_hex.get_sprite_decoration());
    m_decoration_moving_sprite->set_size(m_map->get_decoration_size(from_hex));
    m_decoration_moving_sprite->set_position(event.position.cast<float>() - m_decoration_moving_sprite->get_size() / 2.0f);
    from_hex.disable_decoration = true;

    m_possible_hex_moves = m_game_manager->get_possible_hex_moves(from_hex.get_entity(), from_hex);
    for (HexTile::REF& hex_ref : m_possible_hex_moves)
        hex_ref.get().highlighted = true;
}

void GameInteractionManager::on_left_mouse_button_up(const Event::MouseButton& event)
{
    if (m_selected_unit_type != EntityType::Unknown)
        return;

    dragging = false;
    if (m_decoration_moving_sprite == nullptr)
        return;

    m_to_hex = m_map->get_hex_by_screen_coords(event.position);
    if (m_to_hex.has_value() && engine_utils::contains(m_possible_hex_moves, [this](const HexTile::REF& hex_ref) { return m_to_hex.value().get() == hex_ref.get(); }))
        m_game_manager->move_decoration(m_from_hex.value().get(), m_to_hex.value().get());

    m_from_hex.value().get().disable_decoration = false;
    for (HexTile::REF& hex_ref : m_possible_hex_moves)
        hex_ref.get().highlighted = false;
    m_decoration_moving_sprite = nullptr;
}

void GameInteractionManager::on_right_mouse_button_up(const Event::MouseButton& event)
{
    if (m_selected_unit_type != EntityType::Unknown)
    {
        m_selected_unit_type = EntityType::Unknown;
        m_decoration_moving_sprite = nullptr;
        for (HexTile::REF& hex_ref : m_possible_hex_moves)
            hex_ref.get().highlighted = false;
    }
}