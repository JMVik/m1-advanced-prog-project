#ifndef VILLAGER_HPP
#define VILLAGER_HPP

#include "Konkr/Models/Unit.hpp"

class Villager : public Unit
{
public:
    explicit Villager(int playerId);

    [[nodiscard]] int getPowerLevel() const override { return 1; }

    using SP = std::shared_ptr<Villager>;
};

#endif //VILLAGER_HPP
