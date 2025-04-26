#ifndef KONKR_TOWER_HPP
#define KONKR_TOWER_HPP

#include "Konkr/Models/Building.hpp"

class Tower : public Building
{
public:
    explicit Tower(int playerId);

    [[nodiscard]] HexDecoration get_decoration() const override { return HexDecoration::Tower; }
    [[nodiscard]] int getDefenseLevel() const override { return 2; }
};

#endif // KONKR_TOWER_HPP
