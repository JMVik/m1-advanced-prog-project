#include "Konkr/Managers/GameManager.hpp"

#include "Engine/Managers/SceneManager.hpp"
#include "Engine/Utils/Logs.hpp"

GameManager::GameManager(Map::SP map)
    : m_map(std::move(map))
{
}

bool GameManager::has_selected_hex() const 
{
    return false;
}

void GameManager::update()
{

}
