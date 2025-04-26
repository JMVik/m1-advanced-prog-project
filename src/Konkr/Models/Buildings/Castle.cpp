#include "Castle.hpp"

Castle::Castle(int playerId)
    : Building(playerId)
{
    m_decoration = HexDecoration::Castle;
}