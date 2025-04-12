#ifndef KONKR_GAME_MANAGER_HPP
#define KONKR_GAME_MANAGER_HPP

#include "Engine/Scenes/SceneObject.hpp"
#include "Konkr/Hex/Map.hpp"

class GameManager final : public SceneObject
{
public:
    explicit GameManager(Map::SP map);

    void update() override;

    using SP = std::shared_ptr<GameManager>;

private:
    [[nodiscard]] bool has_selected_hex() const;

    Map::SP m_map;
};

#endif // KONKR_GAME_MANAGER_HPP