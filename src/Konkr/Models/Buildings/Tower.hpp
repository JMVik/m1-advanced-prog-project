#ifndef KONKR_TOWER_HPP
#define KONKR_TOWER_HPP

#include "Konkr/Models/Building.hpp"

class Tower final : public Building
{
public:
    explicit Tower(int player_id);

    [[nodiscard]] HexDecoration get_decoration() const override { return HexDecoration::Tower; }
    [[nodiscard]] int get_level() const override { return 2; }
    [[nodiscard]] int get_price() const override { return 20; }
    [[nodiscard]] int get_cost_per_turn() const override { return 2; }
};

#endif // KONKR_TOWER_HPP
