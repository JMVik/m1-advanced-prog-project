#ifndef KONKR_HEX_HPP
#define KONKR_HEX_HPP

#include "Engine/Math/Math.hpp"
#include "Engine/Graphics/Texture.hpp"
#include "Konkr/Utils/Constants.hpp"

#include <cstdint>
#include <functional>

enum class HexType : std::uint8_t
{
    Unknown,
    Territory,
    Decoration,
};

enum class HexDecoration : std::uint8_t
{
    None,
    Villager,
    Soldier,
    Knight,
    Castle,
    Tower
};

class HexTile
{
public:
    HexTile(int q, int r, int s, HexType type, HexDecoration decoration, int player);

    [[nodiscard]] int q() const { return m_position.x; }
    [[nodiscard]] int r() const { return m_position.y; }
    [[nodiscard]] int s() const { return m_position.z; }
    [[nodiscard]] bool is(const int q, const int r, const int s) const { return m_position == Vector3i{ q, r, s }; }
    [[nodiscard]] HexType get_type() const { return m_type; }
    [[nodiscard]] HexDecoration get_decoration() const { return m_decoration; }
    [[nodiscard]] int get_player() const { return m_player; }
    [[nodiscard]] SpriteType get_sprite_type_tile() const { return m_sprite_tile; }
    [[nodiscard]] SpriteType get_sprite_type_decoration() const { return m_sprite_decoration; }
    [[nodiscard]] bool has_movable_decoration() const;
    [[nodiscard]] Texture::SP get_sprite_tile() const;
    [[nodiscard]] Texture::SP get_sprite_decoration() const;
    void set_decoration(HexDecoration decoration);

    bool operator==(const HexTile& other) const;

    struct Comparator
    {
        bool operator()(const HexTile& a, const HexTile& b) const
        {
            if (a.r() != b.r())
                return a.r() < b.r();
            return a.q() < b.q();
        }
    };

    using REF = std::reference_wrapper<HexTile>;

private:
    void update_sprites();

    Vector3i m_position;
    HexType m_type;
    HexDecoration m_decoration;
    int m_player;
    SpriteType m_sprite_tile = SpriteType::Tile3;
    SpriteType m_sprite_decoration = SpriteType::None;
};

#endif // KONKR_HEX_HPP