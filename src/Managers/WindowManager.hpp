#ifndef PROJECT_WINDOW_MANAGER_HPP
#define PROJECT_WINDOW_MANAGER_HPP

#include <memory>

#include <SDL.h>

class WindowManager
{
public:
    using UP = std::unique_ptr<WindowManager>;

    static SDL_Renderer* GetRenderer();
    
private:
    WindowManager(SDL_Window* window, SDL_Renderer* renderer);

    static WindowManager* s_instance;

    SDL_Window* m_window;
    SDL_Renderer* m_renderer;

    friend class Game;
};

#endif // PROJECT_WINDOW_MANAGER_HPP