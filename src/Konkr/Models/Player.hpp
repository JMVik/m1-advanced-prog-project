#ifndef KONKR_PLAYER_HPP
#define KONKR_PLAYER_HPP

#include <string>
#include <memory>
#include "Engine/Graphics/Color.hpp"

class Player
{
public:
  explicit Player(int id, const std::string& name, const Color& color);

  [[nodiscard]] int get_id() const;
  [[nodiscard]] const std::string& get_name() const;
  [[nodiscard]] const Color& get_color() const;
  [[nodiscard]] int get_money() const;
  [[nodiscard]] int get_score() const;
  [[nodiscard]] int get_owned_territories() const;
  [[nodiscard]] int get_owned_buildings() const;

  void set_name(const std::string& name);
  void set_color(const Color& color);
  void set_money(int amount);
  void add_money(int amount);
  void remove_money(int amount);
  void set_score(int score);
  void add_score(int points);
  void increase_owned_territories();
  void decrease_owned_territories();
  void increase_owned_buildings();
  void decrease_owned_buildings();

  using SP = std::shared_ptr<Player>;

private:
  int m_id;
  std::string m_name;
  Color m_color;
  int m_money{100};
  int m_score{0};
  int m_owned_territories{0};
  int m_owned_buildings{0};
};

#endif