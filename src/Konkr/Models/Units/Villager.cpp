#include "Villager.hpp"

Villager::Villager(int playerId)
    : Unit(playerId)
{
    m_decoration = HexDecoration::Villager;
}