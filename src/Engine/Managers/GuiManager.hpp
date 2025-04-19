#ifndef ENGINE_GUI_MANAGER_HPP
#define ENGINE_GUI_MANAGER_HPP

#include "Engine/Events/Event.hpp"
#include "Engine/Ui/Gui.hpp"

class GuiManager
{
public:
    GuiManager() = default;

    void draw();

    [[nodiscard]] bool is_on_interactable_ui_element(const Vector2f& point) const;
    void on_mouse_move(const Event::MouseMove& event);
    void on_mouse_button_down(const Event::MouseButton& event);
    void on_mouse_button_up(const Event::MouseButton& event);
    void on_window_resize(const Event::WindowResize& event);

    void add_to_main_panel(const GuiWidget::SP& widget);

    static bool debug_mode;

private:
    GuiPanel m_main_panel{};
};

#endif // ENGINE_GUI_MANAGER_HPP