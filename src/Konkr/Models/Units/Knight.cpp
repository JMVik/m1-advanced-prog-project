#include "Knight.hpp"

Knight::Knight(int playerId)
    : Unit(playerId)
{
    m_decoration = HexDecoration::Knight;
}