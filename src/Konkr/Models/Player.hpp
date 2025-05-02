#ifndef KONKR_PLAYER_HPP
#define KONKR_PLAYER_HPP

#include <string>
#include <memory>

#include "Engine/Graphics/Color.hpp"

class Player
{
public:
    Player(const int id, std::string name, const Color& color) : id(id), name(std::move(name)), color(color) {  }

    using SP = std::shared_ptr<Player>;

    int id;
    std::string name;
    Color color;
    int money{ 100 };
    int money_per_turn{ 0 };
    bool dead{ false };
};

#endif // KONKR_PLAYER_HPP