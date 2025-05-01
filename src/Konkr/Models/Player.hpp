#ifndef KONKR_PLAYER_HPP
#define KONKR_PLAYER_HPP

#include <string>
#include <memory>
#include "Engine/Graphics/Color.hpp"

class Player
{
public:
  explicit Player(int id, std::string name, const Color& color);

  int m_id;
  std::string m_name;
  Color m_color;
  int m_money{100};
  int m_money_per_turn{0};
  bool m_dead{false};

  using SP = std::shared_ptr<Player>;
};

#endif // KONKR_PLAYER_HPP