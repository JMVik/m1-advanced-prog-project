#ifndef KONKR_BUILDING_HPP
#define KONKR_BUILDING_HPP

#include "Konkr/Models/Entity.hpp"

class Building : public Entity
{
public:
    using SP = std::shared_ptr<Building>;

    explicit Building(int playerId);

    [[nodiscard]] bool isMovable() const override { return false; }
    [[nodiscard]] bool providesSafety() const override { return true; }

    [[nodiscard]] virtual int getDefenseLevel() const = 0;
};

#endif // KONKR_BUILDING_HPP
