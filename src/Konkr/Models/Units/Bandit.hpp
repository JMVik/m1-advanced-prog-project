#ifndef KONKR_BANDIT_HPP
#define KONKR_BANDIT_HPP

#include "Konkr/Models/Unit.hpp"
#include "Konkr/Utils/Constants.hpp"

class Bandit final : public Unit
{
public:
    explicit Bandit(const int player_id) : Unit(player_id) { }

    [[nodiscard]] HexEntity get_decoration() const override { return HexEntity::Bandit; }
    [[nodiscard]] int get_level() const override { return constants::bandit_level; }

    using SP = std::shared_ptr<Bandit>;
};

#endif // KONKR_BANDIT_HPP
