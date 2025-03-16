#include "Managers/EventManager.hpp"

#include <SDL.h>

#include "SceneManager.hpp"
#include "Utils/Logs.hpp"

namespace
{
    Mouse::Button from_sdl_to_mouse_button(const uint8_t button)
    {
        switch (button)
        {
        case SDL_BUTTON_LEFT:
            return Mouse::Button::Left;
        case SDL_BUTTON_RIGHT:
            return Mouse::Button::Right;
        case SDL_BUTTON_MIDDLE:
            return Mouse::Button::Middle;
        default:
            return Mouse::Button::NotRecognized;
        }
    }

    Keyboard::Key from_sdl_to_keyboard_key(const SDL_Keycode key)
    {
        switch (key)
        {
        case SDLK_a:
            return Keyboard::Key::A;
        case SDLK_b:
            return Keyboard::Key::B;
        case SDLK_c:
            return Keyboard::Key::C;
        case SDLK_d:
            return Keyboard::Key::D;
        case SDLK_e:
            return Keyboard::Key::E;
        case SDLK_f:
            return Keyboard::Key::F;
        case SDLK_g:
            return Keyboard::Key::G;
        case SDLK_h:
            return Keyboard::Key::H;
        case SDLK_i:
            return Keyboard::Key::I;
        case SDLK_j:
            return Keyboard::Key::J;
        case SDLK_k:
            return Keyboard::Key::K;
        case SDLK_l:
            return Keyboard::Key::L;
        case SDLK_m:
            return Keyboard::Key::M;
        case SDLK_n:
            return Keyboard::Key::N;
        case SDLK_o:
            return Keyboard::Key::O;
        case SDLK_p:
            return Keyboard::Key::P;
        case SDLK_q:
            return Keyboard::Key::Q;
        case SDLK_r:
            return Keyboard::Key::R;
        case SDLK_s:
            return Keyboard::Key::S;
        case SDLK_t:
            return Keyboard::Key::T;
        case SDLK_u:
            return Keyboard::Key::U;
        case SDLK_v:
            return Keyboard::Key::V;
        case SDLK_w:
            return Keyboard::Key::W;
        case SDLK_x:
            return Keyboard::Key::X;
        case SDLK_y:
            return Keyboard::Key::Y;
        case SDLK_z:
            return Keyboard::Key::Z;
        case SDLK_LEFT:
            return Keyboard::Key::Left;
        case SDLK_RIGHT:
            return Keyboard::Key::Right;
        case SDLK_UP:
            return Keyboard::Key::Up;
        case SDLK_DOWN:
            return Keyboard::Key::Down;
        default:
            return Keyboard::Key::NotRecognized;
        }
    }
}

EventManager* EventManager::s_instance = nullptr;

EventManager::EventManager()
{
    s_instance = this;
}

void EventManager::poll_events()
{
    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        switch (event.type)
        {
        case SDL_QUIT:
            m_close_app_asked = true;
            break;
        case SDL_MOUSEBUTTONDOWN:
            SceneManager::dispatch_event(Event {
                Event::MouseButton {
                    .button = from_sdl_to_mouse_button(event.button.button),
                    .state = Event::State::Pressed,
                    .x = event.button.x,
                    .y = event.button.y
                }
            });
            break;
        case SDL_MOUSEBUTTONUP:
            SceneManager::dispatch_event(Event{
                Event::MouseButton {
                    .button = from_sdl_to_mouse_button(event.button.button),
                    .state = Event::State::Released,
                    .x = event.button.x,
                    .y = event.button.y
                }
            });
            break;
        case SDL_MOUSEWHEEL:
            SceneManager::dispatch_event(Event {
                Event::MouseWheel {
                    .vertical_delta = event.wheel.y,
                    .horizontal_delta = event.wheel.x
                }
            });
            break;
        case SDL_KEYDOWN:
            SceneManager::dispatch_event(Event {
                Event::KeyboardButton {
                    .key = from_sdl_to_keyboard_key(event.key.keysym.sym),
                    .state = Event::State::Pressed
                }
            });
            break;
        case SDL_KEYUP:
            SceneManager::dispatch_event(Event {
                Event::KeyboardButton {
                    .key = from_sdl_to_keyboard_key(event.key.keysym.sym),
                    .state = Event::State::Released
                }
            });
            break;
        }
    }
}

bool EventManager::close_app_asked()
{
    return s_instance->m_close_app_asked;
}
