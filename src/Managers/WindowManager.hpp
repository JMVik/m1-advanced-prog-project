#ifndef PROJECT_WINDOW_MANAGER_HPP
#define PROJECT_WINDOW_MANAGER_HPP

#include <memory>

class WindowManager
{
public:
    using UP = std::unique_ptr<WindowManager>;

private:
    WindowManager();

    void clear();
    void display();

    static WindowManager* s_instance;
    friend class Game;
};

#endif // PROJECT_WINDOW_MANAGER_HPP