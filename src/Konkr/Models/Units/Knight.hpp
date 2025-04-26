#ifndef KNIGHT_HPP
#define KNIGHT_HPP

#include "Konkr/Models/Unit.hpp"

class Knight : public Unit
{
public:
    explicit Knight(int playerId);

    [[nodiscard]] int getPowerLevel() const override { return 3; }
};

#endif //KNIGHT_HPP
