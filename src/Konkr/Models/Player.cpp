#include "Konkr/Models/Player.hpp"

Player::Player(const int id, std::string name, const Color& color)
    : id(id), name(std::move(name)), color(color)
{
}
