#include <utility>

#include "Managers/GameManager.hpp"

#include "SceneManager.hpp"
#include "Utils/Logs.hpp"

void GameManager::set_map(Map::SP map)
{
    m_map = std::move(map);
}

bool GameManager::has_selected_hex() const {
    return m_map->get_selected_hex().has_value();
}

void GameManager::update()
{
}

void GameManager::on_key_pressed(const Event::KeyboardButton& event) {
    if (event.key == Keyboard::Key::P)
    {
        auto res = has_selected_hex() ? "true" : "false";
        logs::message("A Hex is selected: {}", res);
    }
}
