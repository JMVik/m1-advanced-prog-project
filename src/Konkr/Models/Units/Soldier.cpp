#include "Soldier.hpp"

Soldier::Soldier(int playerId)
    : Unit(playerId)
{
    m_decoration = HexDecoration::Soldier;
}