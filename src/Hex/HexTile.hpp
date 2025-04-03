#ifndef PROJECT_HEX_HPP
#define PROJECT_HEX_HPP

#include "Math/Math.hpp"
#include "Ui/GuiText.hpp"

#include <cstdint>

enum class HexType : std::uint8_t
{
    Unknown,
    Territory,
    Decoration,
};

enum class HexState : std::uint8_t
{
    None,
    Villager,
    Castle,
    Tower
};

class HexTile
{
public:
    HexTile(int q, int r, int s, HexType type, HexState state, int player);

    [[nodiscard]] int q() const { return m_position.x; }
    [[nodiscard]] int r() const { return m_position.y; }
    [[nodiscard]] int s() const { return m_position.z; }
    [[nodiscard]] HexType get_type() const { return m_type; }
    [[nodiscard]] HexState get_state() const { return m_state; }
    [[nodiscard]] int get_player() const { return m_player; }
    [[nodiscard]] const GuiText::SP& get_text() const { return m_text; }

    bool operator==(const HexTile& other) const;

private:
    Vector3i m_position;
    HexType m_type;
    HexState m_state;
    int m_player;
    GuiText::SP m_text;
};

#endif // PROJECT_HEX_HPP