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

    /// <summary>
    /// Get all the possible hex moves for the given entity that may start from the "from" hex.
    /// </summary>
    [[nodiscard]] std::vector<HexTile::REF> get_possible_hex_moves(const Entity::SP& moving_entity, const std::optional<HexTile::REF>& from) const;

    /// <summary>
    /// Move a "decoration" i.e. a unit from one hex to another.
    /// </summary>
    void move_decoration(HexTile& from, HexTile& to);

    /// <summary>
    /// Place a new entity on the "to" hex.
    /// </summary>
    void place_unit(HexTile& to, const HexEntity& entity_type);

    [[nodiscard]] bool can_move_decoration(const HexTile& hex) const;

    [[nodiscard]] int get_current_player() const { return m_player_playing; }
    void set_player_ui(PlayerInfoWidget::SP ui) { m_player_ui = std::move(ui); }

    void end_turn();

    using SP = std::shared_ptr<GameManager>;

private:
    [[nodiscard]] bool path_exist_between(const HexTile& from, const HexTile& to, int player) const;

    /// <summary>
    /// Compute the safe level and the fences of all hexes i.e. check if the hexes are safe or not and in which direction they are not.
    /// </summary>
    void compute_safe_level_and_fences() const;

    /// <summary>
    /// This method will reset the tag "safe" of every hex to false and the safe level to 0.
    /// If the hex has a building it will be tagged "safe" and set the appropriate safe level.
    /// </summary>
    void reset_hexes_safety() const;

    /// <summary>
    /// This method will compute the safety of the buildings i.e. set the tag "safe" of every hex that is a neighbor of a building to true
    /// if the building is owned by the same player and set the appropriate safe level.
    /// </summary>
    void compute_buildings_safety() const;

    /// <summary>
    /// This method will compute the fences for every hex that is tagged "safe" i.e. check for every direction if the neighbor is safe or not.
    /// </summary>
    void compute_fences() const;

    /// <summary>
    /// This method will compute the logic when a move occurs.
    /// </summary>
    void apply_move_logic(const Entity::SP& entity, HexTile& to, std::optional<HexTile::REF> from = std::nullopt);

    [[nodiscard]] int compute_earn() const;
    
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