#ifndef PROJECT_UTILS_HPP
#define PROJECT_UTILS_HPP

#include <string>

#include "Inputs/Keyboard.hpp"
#include "Inputs/Mouse.hpp"

namespace utils
{
    std::string keyboard_key_to_string(Keyboard::Key key);
    std::string mouse_button_to_string(Mouse::Button button);
} // namespace utils

#endif // PROJECT_UTILS_HPP