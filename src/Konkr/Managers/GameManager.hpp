#ifndef KONKR_GAME_MANAGER_HPP
#define KONKR_GAME_MANAGER_HPP

#include <utility>

#include "Engine/Scenes/SceneObject.hpp"
#include "Konkr/Hex/Map.hpp"
#include "Konkr/Models/Player.hpp"
#include "Konkr/Widgets/PlayerInfoWidget.hpp"

class GameManager final : public SceneObject
{
public:
    explicit GameManager(Map::SP map);

    void on_enter() override;

    [[nodiscard]] std::vector<HexTile::REF> get_possible_hex_moves(const Entity::SP& entity, const std::optional<HexTile::REF>& from) const;
    void move_decoration(HexTile& from, HexTile& to);
    void place_unit(HexTile& to, const EntityType& unit_index);
    [[nodiscard]] bool can_move_decoration(const HexTile& hex) const;

    [[nodiscard]] int get_current_player() const { return m_player_playing; }
    void set_player_ui(PlayerInfoWidget::SP ui) { m_player_ui = std::move(ui); }

    void end_turn();

    using SP = std::shared_ptr<GameManager>;

private:
    [[nodiscard]] bool path_exist_between(const HexTile& from, const HexTile& to, int player) const;
    void remove_fences_if_building(HexTile &to) const;
    [[nodiscard]] int compute_earn() const;
    void apply_move_logic(const Entity::SP& entity, HexTile& to, std::optional<HexTile::REF> from = std::nullopt) const;
    void compute_fences() const;
    void start_game();
    void update_player_ui();
    void setup_players();
    [[nodiscard]] Player::SP get_player_by_id(int id) const;

    struct QueueItem
    {
        HexTile tile;
        int priority;

        bool operator<(const QueueItem& other) const
        {
            return priority > other.priority;
        }
    };

    Map::SP m_map;
    PlayerInfoWidget::SP m_player_ui;
    std::vector<Player::SP> m_players;
    PlayerInfoSettings m_settings;
    int m_player_playing { -1 };
    int m_round_number{ 1 };
};

#endif // KONKR_GAME_MANAGER_HPP