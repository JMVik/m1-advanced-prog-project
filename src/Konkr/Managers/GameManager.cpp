#include "Konkr/Managers/GameManager.hpp"

#include "Engine/Managers/SceneManager.hpp"
#include "Engine/Utils/Logs.hpp"

#include <queue>

#include "Engine/Utils/Utils.hpp"

GameManager::GameManager(Map::SP map)
    : m_map(std::move(map))
{
}

std::vector<HexTile::REF> GameManager::get_possible_hex_moves(const HexTile& from) const
{
    HexContainer& hexes = m_map->get_map();
    std::vector<HexTile::REF> possibles_hex_moves = hexes.get_player_hexes(m_player_playing);

    // Remove the hexes that are not reachable from the "from" hex
    std::erase_if(possibles_hex_moves, [this, &from](const HexTile::REF& hex_ref)
    {
        return !path_exist_between(from, hex_ref.get());
    });

    logs::message("Possible hex moves: {}", possibles_hex_moves.size());
    std::vector<HexTile::REF> hex_to_add{};
    // For every possible hex move, get the neighbors that are not already in possibles_hex_moves and check if they are valid for a move
    for (HexTile::REF& hex_ref : possibles_hex_moves)
    {
        std::vector<HexTile::REF> neighbors = hexes.get_neighbors_if(hex_ref.get(), [&possibles_hex_moves, this](HexTile& neighbor)
        {
            // The neighbor is valid for a move if it is not already in possibles_hex_moves, is a territory and is not owned by the player
            if (engine_utils::contains(possibles_hex_moves, [&neighbor](const HexTile::REF& phex_ref) { return phex_ref.get() == neighbor; }))
                return false;

            if (neighbor.get_type() != HexType::Territory)
                return false;

            if (neighbor.get_player() == m_player_playing)
                return false;

            return true;
        });

        hex_to_add.insert(hex_to_add.end(), neighbors.begin(), neighbors.end());
    }

    possibles_hex_moves.insert(possibles_hex_moves.end(), hex_to_add.begin(), hex_to_add.end());

    // Remove the hexes that the player own and have a decoration
    std::erase_if(possibles_hex_moves, [&from](const HexTile::REF& hex_ref)
    {
        return hex_ref.get().get_player() == from.get_player() && hex_ref.get().get_decoration() != HexDecoration::None;
    });

    return possibles_hex_moves;
}

void GameManager::move_decoration(HexTile& from, HexTile& to) const
{
    to.set_decoration(from.get_decoration());
    to.set_player(m_player_playing);
    from.set_decoration(HexDecoration::None);
}

bool GameManager::path_exist_between(const HexTile& from, const HexTile& to) const
{
    if (from == to)
        return true;

    HexContainer& hexes = m_map->get_map();
    std::unordered_map<HexTile, HexTile, HexTile::Hash> came_from;
    std::unordered_map<HexTile, int, HexTile::Hash> cost_so_far;
    std::priority_queue<QueueItem> frontier;
    frontier.emplace(from, 0);
    came_from[from] = from;
    cost_so_far[from] = 0;

    while (!frontier.empty())
    {
        HexTile current = frontier.top().tile;
        frontier.pop();
        if (current == to)
            return true;

        std::vector<HexTile::REF> neighbors = hexes.get_neighbors_if(current, [this](const HexTile& hex)
        {
            return hex.get_player() == m_player_playing;
        });
        for (const HexTile::REF& next_ref : neighbors)
        {
            HexTile& next = next_ref.get();
            const int new_cost = cost_so_far[current] + 1;
            if (!cost_so_far.contains(next) || new_cost < cost_so_far[next])
            {
                cost_so_far[next] = new_cost;
                frontier.emplace(next, new_cost + HexTile::distance(next, to));
                came_from[next] = current;
            }
        }
    }

    return false;
}
