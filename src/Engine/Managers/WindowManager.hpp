#ifndef ENGINE_WINDOW_MANAGER_HPP
#define ENGINE_WINDOW_MANAGER_HPP

#include <memory>
#include <string>

#include "Engine/Math/Math.hpp"

class WindowManager
{
public:
    using UP = std::unique_ptr<WindowManager>;

    static void change_title(const std::string& title);
    static Vector2i get_size();

private:
    WindowManager();

    void clear();
    void display();

    static WindowManager* s_instance;
    friend class Konkr;
};

#endif // ENGINE_WINDOW_MANAGER_HPP