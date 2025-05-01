#ifndef KONKR_UNIT_HPP
#define KONKR_UNIT_HPP

#include "Konkr/Models/Entity.hpp"

class Unit : public Entity {
public:
    using SP = std::shared_ptr<Unit>;

    explicit Unit(int playerId);

    [[nodiscard]] bool is_movable() const override { return !has_moved_in_turn; }

    bool has_moved_in_turn = false;
};

#endif // KONKR_UNIT_HPP
