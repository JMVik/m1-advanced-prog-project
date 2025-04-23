#include <utility>

#include "Konkr/Models/Player.hpp"

Player::Player(int id, std::string name, const Color& color)
    : m_id(id), m_name(std::move(name)), m_color(color)
{
}
