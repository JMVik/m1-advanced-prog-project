#include "Scenes/MenuScene.hpp"

#include "Managers/WindowManager.hpp"
#include "Managers/EventManager.hpp"
#include "Managers/TimeManager.hpp"
#include "Inputs/Mouse.hpp"

#include "Logs.hpp"

void MenuScene::Update()
{
    Event event;
    if (EventManager::IsMouseButtonDown(event))
    {
        Log("Mouse pressed @ {} {}", event.mouseButton.x, event.mouseButton.y);
    }

    if (Mouse::IsButtonDown(Mouse::Left))
    {
        Log("Mouse left down");
    }

    const Vector2i mousePos = Mouse::GetPosition();
    Log("Mouse position: {} {}", mousePos.x, mousePos.y);

    Log("Delta time: {}", TimeManager::GetDeltaTime());
}

void MenuScene::Draw()
{
    constexpr SDL_Rect square_rect{ 50, 50, 100, 100 };
    SDL_SetRenderDrawColor(WindowManager::GetRenderer(), 255, 0, 0, 255);
    SDL_RenderFillRect(WindowManager::GetRenderer(), &square_rect);
}
