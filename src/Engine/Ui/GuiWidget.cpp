#include "Engine/Ui/GuiWidget.hpp"

#include <algorithm>

#include "Engine/Managers/GuiManager.hpp"
#include "Engine/Managers/WindowManager.hpp"
#include "Engine/Utils/Logs.hpp"

namespace
{
    Color get_next_debug_color()
    {
        static constexpr Color debug_colors[] = {
            Color::White,
            Color::Red,
            Color::Green,
            Color::Blue,
            Color::Yellow,
            Color::Magenta,
            Color::Cyan,
            Color::Orange,
            Color::Purple,
            Color::Pink
        };
        static size_t index = 0;
        index = (index + 1) % (sizeof(debug_colors) / sizeof(Color));
        return debug_colors[index];
    }
}

GuiWidget::GuiWidget()
{
    m_debug_color = get_next_debug_color();
}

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

void GuiWidget::set_visible(const bool visible)
{
    m_visible = visible;
    if (m_parent)
        m_parent->update_children_size_and_position();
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

    return std::ranges::any_of(visible_children(), [&point](const SP& child)
    {
        return child->is_on_interactable_element(point);
    });
}

void GuiWidget::on_mouse_move(const Event::MouseMove& event)
{
    for (const SP& child : visible_children())
        child->on_mouse_move(event);
    m_highlighted = false;
    if (contains(event.position.cast<float>()))
        m_highlighted = true;
}

void GuiWidget::on_mouse_button_down(const Event::MouseButton& event)
{
    for (const SP& child : visible_children())
        child->on_mouse_button_down(event);
}

void GuiWidget::on_mouse_button_up(const Event::MouseButton& event)
{
    for (const SP& child : visible_children())
        child->on_mouse_button_up(event);
}

void GuiWidget::add_widget(const SP& widget)
{
    m_children.push_back(widget);
    widget->m_parent = this;
}

void GuiWidget::draw()
{
    if (!m_visible)
        return;

    for (const SP& child : visible_children())
        child->draw();
}

void GuiWidget::draw_debug()
{
    for (const SP& child : visible_children())
        child->draw_debug();
}

void GuiWidget::update_children_size() const
{
    for (const SP& child : visible_children())
    {
        if (child->m_stretch_size != Vector2f::Zero)
            child->set_size(m_size * child->m_stretch_size);
        else if (child->m_size_factor != Vector2f::Zero)
            child->set_size(WindowManager::get_size().cast<float>() / child->m_size_factor);
    }
}

float GuiWidget::compute_total_children_height() const
{
    float total_height = 0.0f;
    for (const SP& child : visible_children())
        total_height += child->get_size().y + m_padding_between_items.y;
    return total_height - m_padding_between_items.y; 
}

float GuiWidget::compute_total_children_width() const
{
    float total_width = 0.0f;
    for (const SP& child : visible_children())
        total_width += child->get_size().x + m_padding_between_items.x;
    return total_width - m_padding_between_items.x;
}

void GuiWidget::update_children_position() const
{
    //TODO: refacto

    if (m_align_items == AlignItems::Row)
    {
        const float total_height = compute_total_children_height();
        float y_position_accumulated = m_position.y + m_size.y / 2.0f - total_height / 2.0f + m_offset_start_items.y;
        for (const SP& child : visible_children())
        {
            Vector2f new_position{};
            new_position.y = y_position_accumulated;
            switch (child->m_horizontal_align)
            {
            case HorizontalAnchor::Center:
                new_position.x = m_position.x + (m_size.x / 2.0f - child->get_size().x / 2.0f);
                break;
            }
            child->set_position(new_position);
            y_position_accumulated += child->get_size().y + m_padding_between_items.y;
        }
    }
    else if (m_align_items == AlignItems::Column)
    {
        const float total_width = compute_total_children_width();
        float x_position_accumulated = m_position.x + m_size.x / 2.0f - total_width / 2.0f + m_offset_start_items.x;
        for (const SP& child : visible_children())
        {
            Vector2f new_position{};
            new_position.x = x_position_accumulated;
            switch (child->m_vertical_align)
            {
            case VerticalAnchor::Center:
                new_position.y = m_position.y + (m_size.y / 2.0f - child->get_size().y / 2.0f);
                break;
            }
            child->set_position(new_position);
            x_position_accumulated += child->get_size().x + m_padding_between_items.x;
        }
    }
    else
    {
        for (const SP& child : visible_children())
        {
            Vector2f new_position{};
            switch (child->m_vertical_align)
            {
            case VerticalAnchor::Center:
                new_position.y = m_position.y + (m_size.y / 2.0f - child->get_size().y / 2.0f);
                break;
            case VerticalAnchor::Bottom:
                new_position.y = m_position.y + m_size.y - child->get_size().y;
                break;
            case VerticalAnchor::Top:
                new_position.y = m_position.y;
                break;
            }
            switch (child->m_horizontal_align)
            {
            case HorizontalAnchor::Center:
                new_position.x = m_position.x + (m_size.x / 2.0f - child->get_size().x / 2.0f);
                break;
            case HorizontalAnchor::Right:
                new_position.x = m_position.x + m_size.x - child->get_size().x;
                break;
            case HorizontalAnchor::Left:
                new_position.x = m_position.x;
                break;
            }
            child->set_position(new_position);
        }
    }
}

void GuiWidget::update_children_size_and_position() const
{
    update_children_size();
    update_children_position();
}
