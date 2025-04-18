#ifndef ENGINE_GUI_WIDGET_HPP
#define ENGINE_GUI_WIDGET_HPP

#include <memory>
#include <vector>

#include "Engine/Events/Event.hpp"
#include "Engine/Math/Math.hpp"
#include "Engine/Ui/Align.hpp"

class GuiWidget
{
public:
    GuiWidget() = default;
    virtual ~GuiWidget() = default;
    GuiWidget(const GuiWidget&) = delete;
    GuiWidget& operator=(const GuiWidget&) = delete;
    GuiWidget(const GuiWidget&&) = delete;
    GuiWidget& operator=(const GuiWidget&&) = delete;

    using SP = std::shared_ptr<GuiWidget>;

    virtual void set_position(const Vector2f& position);
    virtual void set_align(VerticalAlign vertical, HorizontalAlign horizontal);
    virtual void set_pref_size(const Vector2f& size);
    virtual void set_size(const Vector2f& size);
    [[nodiscard]] virtual const Vector2f& get_position() const { return m_position; }
    [[nodiscard]] virtual const Vector2f& get_size() const { return m_size; }
    [[nodiscard]] virtual bool contains(const Vector2f& point) const;

    virtual bool handle_on_mouse_move(const Event::MouseMove& event);
    virtual bool handle_on_mouse_button_down(const Event::MouseButton& event);
    virtual bool handle_on_mouse_button_up(const Event::MouseButton& event);

    void add_widget(const SP& widget);

    virtual void draw();

protected:
    Vector2f m_position;
    Vector2f m_size;
    Vector2f m_size_factor;
    std::vector<SP> m_children;
    GuiWidget* m_parent = nullptr;
    VerticalAlign m_vertical_align = VerticalAlign::Float;
    HorizontalAlign m_horizontal_align = HorizontalAlign::Float;

private:
    void update_children_size_and_position() const;
};

#endif // ENGINE_GUI_WIDGET_HPP