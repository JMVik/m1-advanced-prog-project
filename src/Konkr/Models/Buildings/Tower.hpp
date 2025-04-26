#ifndef TOWER_HPP
#define TOWER_HPP

#include "Konkr/Models/Building.hpp"

class Tower : public Building
{
public:
    explicit Tower(int playerId);

    [[nodiscard]] int getDefenseLevel() const override { return 2; }
};

#endif //TOWER_HPP
