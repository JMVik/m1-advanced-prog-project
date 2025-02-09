#ifndef PROJECT_WINDOW_MANAGER_HPP
#define PROJECT_WINDOW_MANAGER_HPP

class WindowManager
{
public:
    WindowManager() = delete;

private:
    static void clear();
    static void display();

    friend class Game;
};

#endif // PROJECT_WINDOW_MANAGER_HPP