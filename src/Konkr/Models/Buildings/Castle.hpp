#ifndef KONKR_CASTLE_HPP
#define KONKR_CASTLE_HPP

#include "Konkr/Models/Building.hpp"

class Castle : public Building
{
public:
    explicit Castle(int playerId);

    [[nodiscard]] HexDecoration get_decoration() const override { return HexDecoration::Castle; }
    [[nodiscard]] int getDefenseLevel() const override { return 3; }
};

#endif // KONKR_CASTLE_HPP
