#ifndef PROJECT_GAMEMANAGER_HPP
#define PROJECT_GAMEMANAGER_HPP

#include "Scenes/SceneObject.hpp"
#include "Hex/Map.hpp"

class GameManager : public SceneObject
{
public:
  void update() override;
  void on_key_pressed(const Event::KeyboardButton& event) override;

  void set_map(Map::SP map);
  [[nodiscard]] bool has_selected_hex() const;

  using SP = std::shared_ptr<GameManager>;

private:
  Map::SP m_map;
};

#endif