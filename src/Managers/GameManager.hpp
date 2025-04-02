#ifndef PROJECT_GAMEMANAGER_HPP
#define PROJECT_GAMEMANAGER_HPP

#include "Scenes/SceneObject.hpp"
#include "Hex/Map.hpp"

class GameManager : public SceneObject
{
public:
  explicit GameManager() = default;

  void update() override;

  void set_map(const std::shared_ptr<Map> &map);

  using SP = std::shared_ptr<GameManager>;

private:
  Map::SP m_map;
};

#endif