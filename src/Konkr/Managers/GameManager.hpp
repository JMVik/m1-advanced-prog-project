#ifndef KONKR_GAME_MANAGER_HPP
#define KONKR_GAME_MANAGER_HPP

#include "Engine/Scenes/SceneObject.hpp"
#include "Konkr/Hex/Map.hpp"
#include "Konkr/Models/Player.hpp"

class GameManager final : public SceneObject
{
public:
    explicit GameManager(Map::SP map);

    void on_enter() override;

    [[nodiscard]] std::vector<HexTile::REF> get_possible_hex_moves(const HexTile& from) const;
    void move_decoration(HexTile& from, HexTile& to) const;
    [[nodiscard]] bool can_move_decoration(const HexTile& hex) const;

    void set_current_player(int player_id);
    [[nodiscard]] int get_current_player() const;

    using SP = std::shared_ptr<GameManager>;

private:
    [[nodiscard]] bool path_exist_between(const HexTile& from, const HexTile& to) const;
    void start_game();
    void setup_players();
    void compute_fences() const;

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
    std::vector<Player::SP> m_players;
    int m_player_playing{ 1 };
};

#endif // KONKR_GAME_MANAGER_HPP