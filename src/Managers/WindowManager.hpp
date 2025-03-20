#ifndef PROJECT_WINDOW_MANAGER_HPP
#define PROJECT_WINDOW_MANAGER_HPP

#include <memory>
#include <string>

class WindowManager
{
public:
    using UP = std::unique_ptr<WindowManager>;

    static void change_title(const std::string& title);

private:
    WindowManager();

    void clear();
    void display();

    static WindowManager* s_instance;
    friend class Game;
};

#endif // PROJECT_WINDOW_MANAGER_HPP