#ifndef UNIT_HPP
#define UNIT_HPP

#include "Konkr/Models/Entity.hpp"

class Unit : public Entity {
public:
    using SP = std::shared_ptr<Unit>;

    Unit(int playerId);

    [[nodiscard]] bool isMovable() const override { return true; }

    [[nodiscard]] virtual int getPowerLevel() const = 0;
};

#endif //UNIT_HPP
