#include "Konkr/Hex/HexUtils.hpp"

#include <queue>
#include <array>
#include <ranges>
#include "Engine/Utils/Logs.hpp"

std::vector<HexTile::REF> hex_utils::get_possible_hex_moves(HexContainer& hexes, const HexTile& from, const int player)
{
    std::vector<HexTile::REF> result;
    for (HexTile& hex : hexes | std::views::values)
    {
        if (hex.get_player() != player)
            continue;

        if (hex.get_type() == HexType::Decoration || hex.get_decoration() == HexDecoration::Castle || hex.get_decoration() == HexDecoration::Tower)
            continue;

        if (!path_exist_between(hexes, from, hex, player))
            continue;

        result.push_back(std::ref(hex));
    }
    return result;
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

        for (const HexTile& next : get_neighbors(hexes, current, player))
        {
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

std::vector<HexTile> hex_utils::get_neighbors(HexContainer& hexes, const HexTile& hex, const int player)
{
    static constexpr std::array directions = {
        std::tuple { 1, 0, -1 }, std::tuple { 1, -1, 0 }, std::tuple { 0, -1, 1 },
        std::tuple { -1, 0, 1 }, std::tuple { -1, 1, 0 }, std::tuple { 0, 1, -1 }
    };
    std::vector<HexTile> neighbors;
    for (const auto& [dq, dr, ds] : directions)
    {
        const int q = hex.q() + dq;
        const int r = hex.r() + dr;
        const int s = hex.s() + ds;
        if (hexes.contains(q, r, s) && neighbor_good(hexes.at(q, r, s), player))
        {
            neighbors.push_back(std::ref(hexes.at(q, r, s)));
        }
    }
    return neighbors;
}

bool hex_utils::neighbor_good(const HexTile& hex, const int player)
{
    if (hex.get_type() == HexType::Decoration)
        return false;
    if (hex.get_decoration() == HexDecoration::Castle || hex.get_decoration() == HexDecoration::Tower)
        return false;
    if (hex.get_player() != player)
        return false;
    return true;
}
