#ifndef ENGINE_GUI_MANAGER_HPP
#define ENGINE_GUI_MANAGER_HPP

#include "Engine/Events/Event.hpp"
#include "Engine/Ui/Gui.hpp"

class GuiManager
{
public:
    GuiManager() = default;

    void update();
    void draw();

    [[nodiscard]] bool is_on_interactable_ui_element(const Vector2f& point) const;
    [[nodiscard]] bool is_on_clickable_ui_element(const Vector2f& point) const;

    void on_mouse_move(const Event::MouseMove& event);
    void on_mouse_button_down(const Event::MouseButton& event);
    void on_mouse_button_up(const Event::MouseButton& event);
    void on_window_resize(const Event::WindowResize& event);
    void on_text_input(const Event::TextInput& event);
    void on_key_pressed(const Event::KeyboardButton& event);

    void set_layout(const GuiLayout::SP& layout);

    static bool debug_mode;

private:
    std::vector<GuiWidget::SP> m_ui_elements{};
    GuiPanel m_main_widget;
};

#endif // ENGINE_GUI_MANAGER_HPP