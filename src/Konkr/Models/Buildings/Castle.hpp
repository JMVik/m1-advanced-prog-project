#ifndef CASTLE_HPP
#define CASTLE_HPP

#include "Konkr/Models/Building.hpp"

class Castle : public Building
{
public:
    explicit Castle(int playerId);

    [[nodiscard]] int getDefenseLevel() const override { return 3; }
};

#endif //CASTLE_HPP
