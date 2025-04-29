#ifndef KONKR_BUILDING_HPP
#define KONKR_BUILDING_HPP

#include "Konkr/Models/Entity.hpp"

class Building : public Entity
{
public:
    using SP = std::shared_ptr<Building>;

    explicit Building(int playerId);

    [[nodiscard]] bool is_movable() const override { return false; }
    [[nodiscard]] bool provides_safety() const override { return true; }
    [[nodiscard]] int get_price() const override { return 0; }
};

#endif // KONKR_BUILDING_HPP
