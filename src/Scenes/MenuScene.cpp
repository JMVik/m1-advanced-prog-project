#include "MenuScene.hpp"

#include "../Managers/WindowManager.hpp"

void MenuScene::Render()
{
    constexpr SDL_Rect square_rect{ 50, 50, 100, 100 };
    SDL_SetRenderDrawColor(WindowManager::GetRenderer(), 255, 0, 0, 255);
    SDL_RenderFillRect(WindowManager::GetRenderer(), &square_rect);
}
