#ifndef KONKR_UNIT_HPP
#define KONKR_UNIT_HPP

#include "Konkr/Models/Entity.hpp"

class Unit : public Entity
{
public:
    explicit Unit(const int player_id) : Entity(player_id) { }

    using SP = std::shared_ptr<Unit>;

    [[nodiscard]] bool is_building() const override { return false; }
    [[nodiscard]] bool is_movable() const override { return !has_moved_in_turn; }

    bool has_moved_in_turn = false;
};

#endif // KONKR_UNIT_HPP
