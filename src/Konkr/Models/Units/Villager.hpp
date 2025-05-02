#ifndef KONKR_VILLAGER_HPP
#define KONKR_VILLAGER_HPP

#include "Konkr/Models/Unit.hpp"

class Villager final : public Unit
{
public:
    explicit Villager(int player_id);

    [[nodiscard]] HexDecoration get_decoration() const override { return HexDecoration::Villager; }
    [[nodiscard]] int get_level() const override { return 1; }
    [[nodiscard]] int get_price() const override { return 10; }
    [[nodiscard]] int get_cost_per_turn() const override { return 2; }

    using SP = std::shared_ptr<Villager>;
};

#endif // KONKR_VILLAGER_HPP
