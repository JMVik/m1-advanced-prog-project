#ifndef KONKR_UNIT_HPP
#define KONKR_UNIT_HPP

#include "Konkr/Models/Entity.hpp"

class Unit : public Entity {
public:
    using SP = std::shared_ptr<Unit>;

    explicit Unit(int playerId);

    [[nodiscard]] bool isMovable() const override { return true; }
    [[nodiscard]] virtual int getPowerLevel() const = 0;
};

#endif // KONKR_UNIT_HPP
