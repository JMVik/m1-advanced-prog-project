#ifndef PROJECT_HEX_HPP
#define PROJECT_HEX_HPP

#include "Math/Math.hpp"
#include "Managers/SpriteManager.hpp"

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
    [[nodiscard]] HexType get_type() const { return m_type; }
    [[nodiscard]] HexDecoration get_decoration() const { return m_decoration; }
    [[nodiscard]] int get_player() const { return m_player; }
    [[nodiscard]] SpriteName get_sprite_tile() const { return m_sprite_tile; }
    [[nodiscard]] SpriteName get_sprite_decoration() const { return m_sprite_decoration; }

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
    Vector3i m_position;
    HexType m_type;
    HexDecoration m_decoration;
    int m_player;
    SpriteName m_sprite_tile = SpriteName::Tile1;
    SpriteName m_sprite_decoration = SpriteName::None;
};

#endif // PROJECT_HEX_HPP