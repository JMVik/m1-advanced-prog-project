#define SDL_MAIN_HANDLED

#include <SDL.h>

#include "Logs.hpp"

SDL_Window* window = nullptr;
SDL_Renderer* renderer = nullptr;

#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 720
#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))

int main()
{
    Log("Starting SDL...");
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        LogError("Error initializing SDL: {}", SDL_GetError());
        return -1;
    }

    Log("Creating window...");
    window = SDL_CreateWindow("Prog avancee", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
    if (window == nullptr)
    {
        LogError("Error creating window: {}", SDL_GetError());
        return -1;
    }

    Log("Creating renderer...");
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == nullptr)
    {
        LogError("Error creating renderer: {}", SDL_GetError());
        return -1;
    }

    SDL_Rect square_rect;

    square_rect.w = MIN(SCREEN_WIDTH, SCREEN_HEIGHT) / 2;
    square_rect.h = MIN(SCREEN_WIDTH, SCREEN_HEIGHT) / 2;

    square_rect.x = SCREEN_WIDTH / 2 - square_rect.w / 2;
    square_rect.y = SCREEN_HEIGHT / 2 - square_rect.h / 2;

    bool is_running = true;
    while (is_running)
    {
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            {
                is_running = false;
            }
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        SDL_RenderFillRect(renderer, &square_rect);
        SDL_RenderPresent(renderer);
    }

    Log("Shutting down SDL...");
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}