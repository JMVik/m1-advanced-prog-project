#ifndef KONKR_CASTLE_HPP
#define KONKR_CASTLE_HPP

#include "Konkr/Models/Building.hpp"

class Castle final : public Building
{
public:
    explicit Castle(int player_id);

    [[nodiscard]] HexDecoration get_decoration() const override { return HexDecoration::Castle; }
    [[nodiscard]] int get_level() const override { return 1; }
    [[nodiscard]] int get_cost_per_turn() const override { return 2; }
};

#endif // KONKR_CASTLE_HPP
