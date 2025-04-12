#ifndef ENGINE_UTILS_HPP
#define ENGINE_UTILS_HPP

#include <string>

#include "Engine/Inputs/Keyboard.hpp"
#include "Engine/Inputs/Mouse.hpp"

namespace utils
{
    std::string keyboard_key_to_string(Keyboard::Key key);
    std::string mouse_button_to_string(Mouse::Button button);
} // namespace utils

#endif // ENGINE_UTILS_HPP