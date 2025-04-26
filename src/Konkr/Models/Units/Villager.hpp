#ifndef KONKR_VILLAGER_HPP
#define KONKR_VILLAGER_HPP

#include "Konkr/Models/Unit.hpp"

class Villager : public Unit
{
public:
    explicit Villager(int playerId);

    [[nodiscard]] HexDecoration get_decoration() const override { return HexDecoration::Villager; }
    [[nodiscard]] int getPowerLevel() const override { return 1; }

    using SP = std::shared_ptr<Villager>;
};

#endif // KONKR_VILLAGER_HPP
