#ifndef KONKR_SOLDIER_HPP
#define KONKR_SOLDIER_HPP

#include "Konkr/Models/Unit.hpp"

class Soldier final : public Unit
{
public:
    explicit Soldier(int player_id);

    [[nodiscard]] HexDecoration get_decoration() const override { return HexDecoration::Soldier; }
    [[nodiscard]] int get_level() const override { return 2; }
    [[nodiscard]] int get_price() const override { return 20; }
    [[nodiscard]] int get_cost_per_turn() const override { return 6; }
};

#endif // KONKR_SOLDIER_HPP
