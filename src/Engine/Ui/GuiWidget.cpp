#include "Engine/Ui/GuiWidget.hpp"

#include <algorithm>

#include "Engine/Managers/WindowManager.hpp"
#include "Engine/Utils/Logs.hpp"

void GuiWidget::set_position(const Vector2f& position)
{
    m_position = position;
    update_children_size_and_position();
}

void GuiWidget::set_pref_size(const Vector2f& size)
{
    m_size = size;
    m_size_factor = WindowManager::get_size().cast<float>() / size;
}

void GuiWidget::set_size(const Vector2f& size)
{
    m_size = size;
    update_children_size_and_position();
}

void GuiWidget::set_align(const VerticalAlign vertical, const HorizontalAlign horizontal)
{
    m_vertical_align = vertical;
    m_horizontal_align = horizontal;
}

bool GuiWidget::contains(const Vector2f& point) const
{
    return point.x >= m_position.x && point.x <= m_position.x + m_size.x &&
           point.y >= m_position.y && point.y <= m_position.y + m_size.y;
}

bool GuiWidget::is_on_interactable_element(const Vector2f& point) const
{
    if (m_interactable && contains(point))
        return true;

    return std::ranges::any_of(m_children, [&point](const SP& child)
    {
        return child->is_on_interactable_element(point);
    });
}

void GuiWidget::on_mouse_move(const Event::MouseMove& event)
{
    for (const SP& child : m_children)
        child->on_mouse_move(event);
    m_highlighted = false;
    if (contains(event.position.cast<float>()))
        m_highlighted = true;
}

void GuiWidget::on_mouse_button_down(const Event::MouseButton& event)
{
    for (const SP& child : m_children)
        child->on_mouse_button_down(event);
}

void GuiWidget::on_mouse_button_up(const Event::MouseButton& event)
{
    for (const SP& child : m_children)
        child->on_mouse_button_up(event);
}

void GuiWidget::add_widget(const SP& widget)
{
    m_children.push_back(widget);
    widget->m_parent = this;
}

void GuiWidget::draw()
{
    for (const SP& child : m_children)
        child->draw();
}

void GuiWidget::update_children_size_and_position() const
{
    for (const SP& child : m_children)
    {
        child->set_size(WindowManager::get_size().cast<float>() / child->m_size_factor);

        Vector2f new_position{};
        switch (child->m_vertical_align)
        {
        case VerticalAlign::Center:
            new_position.y = m_position.y + (m_size.y / 2.0f - child->get_size().y / 2.0f);
            break;
        case VerticalAlign::Bottom:
            new_position.y = m_position.y + m_size.y - child->get_size().y;
            break;
        }
        switch (child->m_horizontal_align)
        {
        case HorizontalAlign::Center:
            new_position.x = m_position.x + (m_size.x / 2.0f - child->get_size().x / 2.0f);
            break;
        }
        child->set_position(new_position);
    }
}
