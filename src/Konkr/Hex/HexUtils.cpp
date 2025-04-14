#include "Konkr/Hex/HexUtils.hpp"

#include <queue>
#include <ranges>
#include "Engine/Utils/Logs.hpp"

std::vector<HexTile::REF> hex_utils::get_possible_hex_moves(HexContainer& hexes, const HexTile& from, const int player)
{
    std::vector<HexTile::REF> possibles_hex_moves = hexes.get_player_hexes(player);

    // Remove the hexes that are not reachable from the "from" hex
    std::erase_if(possibles_hex_moves, [&from, &hexes](const HexTile::REF& hex_ref)
    {
        return !path_exist_between(hexes, from, hex_ref.get(), from.get_player());
    });

    // For every possible hex move, get the neighbors that are not already in possibles_hex_moves and check if they are valid for a move
    for (HexTile::REF& hex_ref : possibles_hex_moves)
    {
        std::vector<HexTile::REF> neighbors = hexes.get_neighbors_if(hex_ref.get(), [&possibles_hex_moves, &hexes](HexTile& hex)
        {
            if (std::ranges::find_if(possibles_hex_moves, [&hex](const HexTile::REF& phex_ref){ return phex_ref.get() == hex; }) != possibles_hex_moves.end())
                return false;

            if (hex.get_type() != HexType::Territory)
                return false;

            return true;
        });

        possibles_hex_moves.insert(possibles_hex_moves.end(), neighbors.begin(), neighbors.end());
    }

    // Remove the hexes that the player own and have a decoration
    std::erase_if(possibles_hex_moves, [&from](const HexTile::REF& hex_ref)
    {
        return hex_ref.get().get_player() == from.get_player() && hex_ref.get().get_decoration() != HexDecoration::None;
    });

    return possibles_hex_moves;
}

bool hex_utils::path_exist_between(HexContainer& hexes, const HexTile& from, const HexTile& to, int player)
{
    if (from == to)
        return true;

    struct QueueItem
    {
        HexTile tile;
        int priority;

        bool operator<(const QueueItem& other) const
        {
            return priority > other.priority;
        }
    };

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

        std::vector<HexTile::REF> neighbors = hexes.get_neighbors_if(current, [player](const HexTile& hex)
        {
            return hex.get_player() == player;
        });
        for (const HexTile::REF& next_ref : neighbors)
        {
            HexTile& next = next_ref.get();
            const int new_cost = cost_so_far[current] + 1;
            if (!cost_so_far.contains(next) || new_cost < cost_so_far[next])
            {
                cost_so_far[next] = new_cost;
                frontier.emplace(next, new_cost + distance(next, to));
                came_from[next] = current;
            }
        }
    }

    return false;
}

int hex_utils::distance(const HexTile& from, const HexTile& to)
{
    return std::abs(from.q() - to.q()) + std::abs(from.r() - to.r()) + std::abs(from.s() - to.s());
}
