#include "Tower.hpp"

Tower::Tower(int playerId)
    : Building(playerId)
{
    m_decoration = HexDecoration::Tower;
}