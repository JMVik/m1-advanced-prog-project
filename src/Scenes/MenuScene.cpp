#include "MenuScene.hpp"

#include "../Managers/WindowManager.hpp"
#include "../Managers/EventManager.hpp"

#include "../Logs.hpp"

void MenuScene::Update()
{
    Event event;
    if (EventManager::IsMouseButtonDown(event))
    {
        Log("Mouse pressed @ {} {}", event.mouseButton.x, event.mouseButton.y);
    }
}

void MenuScene::Draw()
{
    constexpr SDL_Rect square_rect{ 50, 50, 100, 100 };
    SDL_SetRenderDrawColor(WindowManager::GetRenderer(), 255, 0, 0, 255);
    SDL_RenderFillRect(WindowManager::GetRenderer(), &square_rect);
}
