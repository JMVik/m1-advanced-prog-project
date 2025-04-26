#ifndef KONKR_SOLDIER_HPP
#define KONKR_SOLDIER_HPP

#include "Konkr/Models/Unit.hpp"

class Soldier : public Unit
{
public:
    explicit Soldier(int playerId);

    [[nodiscard]] HexDecoration get_decoration() const override { return HexDecoration::Soldier; }
    [[nodiscard]] int getPowerLevel() const override { return 2; }
};

#endif // KONKR_SOLDIER_HPP
