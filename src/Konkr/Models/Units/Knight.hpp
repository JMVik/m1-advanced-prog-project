#ifndef KONKR_KNIGHT_HPP
#define KONKR_KNIGHT_HPP

#include "Konkr/Models/Unit.hpp"

class Knight final : public Unit
{
public:
    explicit Knight(int player_id);

    [[nodiscard]] HexDecoration get_decoration() const override { return HexDecoration::Knight; }
    [[nodiscard]] int get_level() const override { return 3; }
    [[nodiscard]] int get_price() const override { return 40; }
    [[nodiscard]] int get_cost_per_turn() const override { return 18; }
};

#endif // KONKR_KNIGHT_HPP
