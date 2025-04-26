#ifndef SOLDIER_HPP
#define SOLDIER_HPP

#include "Konkr/Models/Unit.hpp"

class Soldier : public Unit
{
public:
    explicit Soldier(int playerId);

    [[nodiscard]] int getPowerLevel() const override { return 2; }
};

#endif //SOLDIER_HPP
