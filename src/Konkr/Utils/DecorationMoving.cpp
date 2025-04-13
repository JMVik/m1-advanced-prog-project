#include "Konkr/Utils/DecorationMoving.hpp"

#include "Engine/Managers/SpriteManager.hpp"

DecorationMoving::DecorationMoving(const HexTile::REF& hex_ref)
    : Sprite(hex_ref.get().get_sprite_decoration()), m_hex_ref(hex_ref), m_hex_decoration(hex_ref.get().get_decoration())
{
    m_hex_ref.get().set_decoration(HexDecoration::None);
}

void DecorationMoving::revert() const
{
    m_hex_ref.get().set_decoration(m_hex_decoration);
}
