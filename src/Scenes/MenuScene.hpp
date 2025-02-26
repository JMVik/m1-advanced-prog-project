#ifndef PROJECT_MENU_SCENE_HPP
#define PROJECT_MENU_SCENE_HPP

#include "Scenes/Scene.hpp"
#include "Utils/Sdl.hpp"

class MenuScene final : public Scene
{
public:
    void init() override;
    void update() override;
    void draw() override;

private:
    SDL_Texture* m_texture = nullptr;
    SDL_Rect m_dest_rect{};
};

#endif // PROJECT_MENU_SCENE_HPP