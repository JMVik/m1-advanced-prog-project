#ifndef KONKR_KNIGHT_HPP
#define KONKR_KNIGHT_HPP

#include "Konkr/Models/Unit.hpp"

class Knight : public Unit
{
public:
    explicit Knight(int playerId);

    [[nodiscard]] HexDecoration get_decoration() const override { return HexDecoration::Knight; }
    [[nodiscard]] int getPowerLevel() const override { return 3; }
};

#endif // KONKR_KNIGHT_HPP
