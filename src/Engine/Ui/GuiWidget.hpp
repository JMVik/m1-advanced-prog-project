#ifndef ENGINE_GUI_WIDGET_HPP
#define ENGINE_GUI_WIDGET_HPP

#include <memory>

#include "Engine/Math/Vector2.hpp"

class GuiWidget
{
public:
    GuiWidget() = default;
    virtual ~GuiWidget() = default;
    GuiWidget(const GuiWidget&) = delete;
    GuiWidget& operator=(const GuiWidget&) = delete;
    GuiWidget(const GuiWidget&&) = delete;
    GuiWidget& operator=(const GuiWidget&&) = delete;

    virtual void set_position(const Vector2f& position) { m_position = position; }
    virtual void set_size(const Vector2f& size) { m_size = size; }
    [[nodiscard]] virtual const Vector2f& get_position() const { return m_position; }
    [[nodiscard]] virtual const Vector2f& get_size() const { return m_size; }

    virtual void draw() = 0;

    using SP = std::shared_ptr<GuiWidget>;

protected:
    Vector2f m_position;
    Vector2f m_size;
};

#endif // ENGINE_GUI_WIDGET_HPP