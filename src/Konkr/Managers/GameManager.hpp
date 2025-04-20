#ifndef KONKR_GAME_MANAGER_HPP
#define KONKR_GAME_MANAGER_HPP

#include "Engine/Scenes/SceneObject.hpp"
#include "Konkr/Hex/Map.hpp"

class GameManager final : public SceneObject
{
public:
    explicit GameManager(Map::SP map);

    void on_enter() override;

    [[nodiscard]] std::vector<HexTile::REF> get_possible_hex_moves(const HexTile& from) const;
    void move_decoration(HexTile& from, HexTile& to) const;
    [[nodiscard]] bool can_move_decoration(const HexTile& hex) const;

    using SP = std::shared_ptr<GameManager>;

private:
    [[nodiscard]] bool path_exist_between(const HexTile& from, const HexTile& to) const;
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
    int m_player_playing{ 1 };
};

#endif // KONKR_GAME_MANAGER_HPP