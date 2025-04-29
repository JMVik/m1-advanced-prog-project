#ifndef KONKR_KNIGHT_HPP
#define KONKR_KNIGHT_HPP

#include "Konkr/Models/Unit.hpp"

class Knight : public Unit
{
public:
    explicit Knight(int playerId);

    [[nodiscard]] HexDecoration get_decoration() const override { return HexDecoration::Knight; }
    [[nodiscard]] int get_level() const override { return 3; }
    [[nodiscard]] int get_price() const override { return 40; }
};

#endif // KONKR_KNIGHT_HPP
