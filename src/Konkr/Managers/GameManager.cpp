#include "Konkr/Managers/GameManager.hpp"

#include "Engine/Managers/SceneManager.hpp"

#include <queue>
#include <utility>

#include "Engine/Utils/Random.hpp"
#include "Engine/Utils/Utils.hpp"
#include "Konkr/Models/Player.hpp"
#include "Konkr/Models/Buildings/Castle.hpp"
#include "Konkr/Models/Buildings/Tower.hpp"
#include "Konkr/Models/Units/Knight.hpp"
#include "Konkr/Models/Units/Soldier.hpp"
#include "Konkr/Models/Units/Villager.hpp"

GameManager::GameManager(Map::SP map)
    : m_map(std::move(map))
{ }

void GameManager::on_enter()
{
    compute_safe_level_and_fences();
    start_game();
}

std::vector<HexTile::REF> GameManager::get_possible_hex_moves(const Entity::SP& moving_entity, const std::optional<HexTile::REF>& from) const
{
    HexContainer& hexes = m_map->get_map();

    // First, get all the hexes that the player owns.
    std::vector<HexTile::REF> possibles_hex_moves = hexes.get_player_hexes(m_player_playing);

    // If the "from" hex has value, remove the hexes that are not reachable from the "from" hex.
    if (from.has_value())
    {
        std::erase_if(possibles_hex_moves, [this, &from](const HexTile::REF& hex_ref)
        {
            return !path_exist_between(from.value().get(), hex_ref.get(), m_player_playing);
        });
    }
    // Else, we remove the hexes that are not reachable from at least one building own by the player
    else
    {
        std::vector<HexTile::REF> buildings;
        std::ranges::copy_if(possibles_hex_moves, std::back_inserter(buildings), [](const HexTile::REF& hex_ref) { return hex_ref.get().has_building(); });
        std::erase_if(possibles_hex_moves, [this, &buildings](const HexTile::REF& hex_ref)
        {
            return !std::ranges::any_of(buildings, [this, &hex_ref](const HexTile::REF& building_ref)
            {
                return path_exist_between(building_ref.get(), hex_ref.get(), m_player_playing);
            });
        });
    }

    // For every possible hex move, get the neighbors that are not already in possibles_hex_moves and check if they are valid for a move.
    std::vector<HexTile::REF> hex_to_add{};
    for (HexTile::REF& possible_hex_move_ref : possibles_hex_moves)
    {
        std::vector<HexTile::REF> neighbors = hexes.get_neighbors_if(possible_hex_move_ref.get(), [&possibles_hex_moves, moving_entity, this](HexTile& neighbor)
        {
            // Neighbor is valid if it is not already in possibles_hex_moves
            if (engine_utils::contains(possibles_hex_moves, [&neighbor](const HexTile::REF& hex_ref) { return hex_ref.get() == neighbor; }))
                return false;

            // Neighbor is valid if it is a territory
            if (neighbor.get_type() != HexType::Territory)
                return false;

            // Neighbor is valid if it has an entity not own by the player and the entity is not stronger than the entity that is moving
            if (neighbor.has_entity() && neighbor.get_player() != m_player_playing && moving_entity->get_level() <= neighbor.get_entity()->get_level())
                return false;

            // Neighbor is valid if the safe level of the neighbor is not stronger than the entity that is moving
            if (moving_entity->get_level() <= neighbor.safe_level)
                return false;

            return true;
        });

        hex_to_add.insert(hex_to_add.end(), neighbors.begin(), neighbors.end());
    }
    possibles_hex_moves.insert(possibles_hex_moves.end(), hex_to_add.begin(), hex_to_add.end());

    // Remove the hexes with buildings that the player own, the hexes with units that the player own and if the moving_entity is
    // a building, remove the hexes that the player do not own.
    std::erase_if(possibles_hex_moves, [this, &moving_entity](const HexTile::REF& hex_ref) // TODO: Merge same level unit
    {
        const HexTile& hex = hex_ref.get();
        return
            (hex.has_building() && hex.get_player() == m_player_playing) ||
            (hex.has_entity() && !hex.has_building() && hex.get_player() == m_player_playing) ||
            (moving_entity->is_building() && hex.get_player() != m_player_playing);
    });

    return possibles_hex_moves;
}

void GameManager::remove_fences_if_building(HexTile &to) const
{
    if (to.has_building())
    {
        // If the tile has a building, we need to remove the fences of the neighbors that are owned by the player of the "to" tile.
        std::vector<HexTile::REF> neighbors = m_map->get_map().get_neighbors_if(to, [&to](const HexTile& hex)
        {
            return hex.get_player() == to.get_player();
        });
        for (const HexTile::REF& neighbor_ref : neighbors)
        {
            neighbor_ref.get().remove_fences();
            neighbor_ref.get().safe = false;
        }
    }
}

void GameManager::move_decoration(HexTile& from, HexTile& to)
{
    to.set_entity(from.get_entity());
    to.set_player(from.get_player());
    from.set_entity(nullptr);
    compute_safe_level_and_fences();
    //remove_fences_if_building(to);
    //apply_move_logic(from.get_entity(), to, from);

    //for (const Player::SP& player : m_players)
    //{
    //    if (!player->dead)
    //    {
    //        HexContainer& hexes = m_map->get_map();
    //        std::vector<HexTile::REF> hexes_own_by_player = hexes.get_player_hexes(player->id);
    //        if (hexes_own_by_player.empty())
    //            player->dead = true;
    //    }
    //}

    //std::vector<Player::SP> alive_players;
    //std::ranges::copy_if(m_players, std::back_inserter(alive_players), [](const Player::SP& player) { return !player->dead; });

    //if (alive_players.size() <= 1)
    //    logs::message("Ahahahahahah");

    //update_player_ui();
}

void GameManager::place_unit(HexTile& to, const EntityType& entity_type)
{
    //remove_fences_if_building(to);

    Entity::SP entity = nullptr;

    switch (entity_type)
    {
        case EntityType::Villager:
            entity = std::make_shared<Villager>(m_player_playing);
            break;
        case EntityType::Soldier:
            entity = std::make_shared<Soldier>(m_player_playing);
            break;
        case EntityType::Knight:
            entity = std::make_shared<Knight>(m_player_playing);
            break;
        case EntityType::Tower:
            entity = std::make_shared<Tower>(m_player_playing);
            break;
    }

    to.set_player(m_player_playing);
    to.set_entity(entity);
    compute_safe_level_and_fences();

    //apply_move_logic(entity, to);
    //get_player_by_id(m_player_playing)->money -= entity->get_price();
    //update_player_ui();
}

void GameManager::apply_move_logic(const Entity::SP& entity, HexTile& to, std::optional<HexTile::REF> from) const
{
    const bool castle_captured = to.has_building() &&
                               to.get_entity() &&
                               dynamic_cast<Castle*>(to.get_entity().get()) != nullptr &&
                               to.get_player() != m_player_playing;

    std::vector<HexTile::REF> territories_before_capture;
    int previous_owner = -1;
    if (castle_captured) {
        HexContainer& hexes = m_map->get_map();
        previous_owner = to.get_player();
        territories_before_capture = hexes.get_player_hexes(previous_owner);
    }

    if (auto* unit = dynamic_cast<Unit*>(entity.get()); unit && to.get_player() != m_player_playing)
        unit->has_moved_in_turn = true;

    to.set_entity(entity);
    to.set_player(m_player_playing);
    to.safe = false;
    to.remove_fences();

    if (dynamic_cast<Building*>(entity.get()))
        to.safe = true;

    if (from.has_value())
        from->get().set_entity(nullptr);

    if (castle_captured) {
        HexContainer& hexes = m_map->get_map();

        std::vector<HexTile::REF> remaining_castles = hexes.get_hexes_if([&to, previous_owner](const HexTile& hex) {
            return hex.has_building() &&
                   hex.get_entity() &&
                   dynamic_cast<Castle*>(hex.get_entity().get()) != nullptr &&
                   hex.get_player() == previous_owner &&
                   &hex != &to;
        });

        for (HexTile::REF& territory_ref : territories_before_capture) {
            bool has_path_to_castle = false;

            // Check if there is a path from the territory to another castle of the player
            for (const HexTile::REF& castle_ref : remaining_castles) {
                if (path_exist_between(territory_ref.get(), castle_ref.get(), previous_owner)) {
                    has_path_to_castle = true;
                    break;
                }
            }

            // If not, the territory is unowned
            if (!has_path_to_castle) {
                territory_ref.get().set_player(-1);
            }
        }
    }

    compute_safe_level_and_fences();

    get_player_by_id(m_player_playing)->money_per_turn = compute_earn();
}

bool GameManager::can_move_decoration(const HexTile& hex) const
{
    return hex.has_movable_decoration() && hex.get_player() == m_player_playing;
}

bool GameManager::path_exist_between(const HexTile& from, const HexTile& to, int player) const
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

        std::vector<HexTile::REF> neighbors = hexes.get_neighbors_if(current, [this, player](const HexTile& hex)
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
                frontier.emplace(next, new_cost + HexTile::distance(next, to));
                came_from[next] = current;
            }
        }
    }

    return false;
}

void GameManager::compute_safe_level_and_fences() const
{
    HexContainer& hexes = m_map->get_map();

    // Reset all the "safety" of the hexes and remove the fences.
    for (HexTile& hex : hexes | std::views::values)
    {
        hex.safe_level = 0;
        hex.safe = false;
        hex.remove_fences();
    }

    const std::vector<HexTile::REF> hexes_with_building = hexes.get_hexes_if([](const HexTile& hex) { return hex.has_building(); });
    for (const HexTile::REF& hex_with_building_ref : hexes_with_building)
    {
        hex_with_building_ref.get().safe = true;
        hex_with_building_ref.get().safe_level = hex_with_building_ref.get().get_entity()->get_level();
    }

    for (const HexTile::REF& hex_with_building_ref : hexes_with_building)
    {
        // For every hexes that has a building, check the neighbors of the building and set them as "safe" if they are i.e. if they are owned by the same player.
        std::vector<HexTile::REF> neighbors = hexes.get_neighbors_if(hex_with_building_ref.get(), [&hex_with_building_ref](const HexTile& neighbor)
        {
            if (neighbor.get_player() != hex_with_building_ref.get().get_player())
                return false;

            return true;
        });
        for (const HexTile::REF& neighbor_ref : neighbors)
        {
            neighbor_ref.get().safe = true;
            neighbor_ref.get().safe_level = hex_with_building_ref.get().get_entity()->get_level();
        }
    }

    // For every hex that are tagged "safe", check for every direction if the neighbor is safe or not. If it's the case then, we don't have to put a fence.
    const std::vector<HexTile::REF> hexes_safe = hexes.get_hexes_if([](const HexTile& hex) { return hex.safe; });
    for (const HexTile::REF& hex_ref : hexes_safe)
    {
        HexTile& hex = hex_ref.get();
        for (const HexDirection direction : AllHexDirections)
        {
            std::optional<HexTile::REF> neighbor_ref = hexes.get_neighbor(hex, direction);
            const bool need_fence = !neighbor_ref.has_value() || !neighbor_ref.value().get().safe;
            hex.set_fence(direction, need_fence);
        }
    }
}

void GameManager::start_game()
{
    setup_players();
    m_round_number = 1;
}

void GameManager::update_player_ui()
{
    m_settings.player = get_player_by_id(m_player_playing);
    std::vector<EntityType> entities;
    if (m_settings.player.get()->money < 40)
        entities.push_back(EntityType::Knight);
    if (m_settings.player.get()->money < 20)
    {
        entities.push_back(EntityType::Soldier);
        entities.push_back(EntityType::Tower);
    }
    if (m_settings.player.get()->money < 10)
        entities.push_back(EntityType::Villager);
    m_settings.not_buyable_entities = entities;
    m_player_ui->set_player_info(m_settings);
}

void GameManager::end_turn()
{
    HexContainer& hexes = m_map->get_map();
    std::vector<HexTile::REF> hexes_own_by_player = hexes.get_player_hexes(m_player_playing);
    for (const HexTile::REF& hex_ref : hexes_own_by_player)
    {
        if (auto* unit = dynamic_cast<Unit*>(hex_ref.get().get_entity().get()))
            unit->has_moved_in_turn = false;
    }

    m_player_playing = (m_player_playing % m_players.size()) + 1;
    Player::SP next_player = get_player_by_id(m_player_playing);
    next_player->money_per_turn = compute_earn();
    next_player->money += next_player->money_per_turn;
    update_player_ui();
}

int GameManager::compute_earn() const
{
    HexContainer& hexes = m_map->get_map();
    std::vector<HexTile::REF> hexes_own_by_player = hexes.get_player_hexes(m_player_playing);

    // Check all hexes own by current player if there is an entity in order to get total cost of the army
    int earn = static_cast<int>(hexes_own_by_player.size());
    for (const HexTile::REF& hex_ref : hexes_own_by_player)
        if (hex_ref.get().has_entity())
            earn -= hex_ref.get().get_entity()->get_cost_per_turn();

    return earn;
}

void GameManager::setup_players()
{
    m_players.push_back(std::make_shared<Player>(1, "Player 1", Color(255, 0, 0, 255)));
    m_players.push_back(std::make_shared<Player>(2, "Player 2", Color(0, 0, 255, 255)));

    m_player_playing = 1; // m_players[random::next(0, static_cast<int>(m_players.size() - 1))]->id;
    get_player_by_id(m_player_playing)->money_per_turn = compute_earn();
    update_player_ui();
}

Player::SP GameManager::get_player_by_id(const int id) const
{
    for (const Player::SP& player : m_players)
        if (player->id == id)
            return player;
    return nullptr;
}