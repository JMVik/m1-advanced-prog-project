#ifndef KONKR_DECORATION_MOVING_HPP
#define KONKR_DECORATION_MOVING_HPP

#include "Engine/Graphics/Sprite.hpp"
#include "Konkr/Hex/HexTile.hpp"

class DecorationMoving final : public Sprite
{
public:
    explicit DecorationMoving(const HexTile::REF& hex_ref);

    void revert() const;

    using SP = std::shared_ptr<DecorationMoving>;

private:
    HexTile::REF m_hex_ref;
    HexDecoration m_hex_decoration = HexDecoration::None;
};

#endif // KONKR_DECORATION_MOVING_HPP