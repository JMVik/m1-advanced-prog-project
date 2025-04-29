#ifndef KONKR_UNIT_HPP
#define KONKR_UNIT_HPP

#include "Konkr/Models/Entity.hpp"

class Unit : public Entity {
public:
    using SP = std::shared_ptr<Unit>;

    explicit Unit(int playerId);

    [[nodiscard]] bool is_movable() const override { return true; }
};

#endif // KONKR_UNIT_HPP
