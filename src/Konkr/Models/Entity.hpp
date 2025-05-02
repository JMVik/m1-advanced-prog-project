#ifndef KONKR_ENTITY_HPP
#define KONKR_ENTITY_HPP

#include "Engine/Graphics/Texture.hpp"
#include "Konkr/Utils/Constants.hpp"

class Entity
{
public:
    explicit Entity(int player_id);
    virtual ~Entity() = default;
    Entity(const Entity&) = delete;
    Entity& operator=(const Entity&) = delete;
    Entity(Entity&&) = delete;
    Entity& operator=(Entity&&) = delete;

    [[nodiscard]] int get_player_id() const { return m_playerId; }
    void set_player_id(const int playerId) { m_playerId = playerId; }

    [[nodiscard]] virtual HexDecoration get_decoration() const { return HexDecoration::None; }
    [[nodiscard]] virtual bool is_movable() const = 0;
    [[nodiscard]] virtual bool is_building() const = 0;
    [[nodiscard]] virtual int get_level() const = 0;
    [[nodiscard]] virtual int get_price() const { return 0; }
    [[nodiscard]] virtual int get_cost_per_turn() const = 0;

    using SP = std::shared_ptr<Entity>;

protected:
    int m_playerId;
};

#endif // KONKR_ENTITY_HPP
