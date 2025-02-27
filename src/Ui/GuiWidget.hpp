#ifndef PROJECT_GUI_WIDGET_HPP
#define PROJECT_GUI_WIDGET_HPP

#include <memory>

#include "Math/Vector2.hpp"

class GuiWidget
{
public:
    GuiWidget() = default;
    GuiWidget(const GuiWidget&) = delete;
    GuiWidget& operator=(const GuiWidget&) = delete;
    GuiWidget(const GuiWidget&&) = delete;
    GuiWidget& operator=(const GuiWidget&&) = delete;
    virtual ~GuiWidget() = default;

    void set_position(const Vector2i& position) { m_position = position; }
    void set_size(const Vector2i& size) { m_size = size; }

    virtual void draw() = 0;

    using SP = std::shared_ptr<GuiWidget>;

protected:
    Vector2i m_position;
    Vector2i m_size;
};

#endif // PROJECT_GUI_WIDGET_HPP