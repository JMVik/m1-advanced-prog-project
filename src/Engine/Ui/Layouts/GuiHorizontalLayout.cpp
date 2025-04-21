#include "Engine/Ui/Layouts/GuiHorizontalLayout.hpp"

#include "Engine/Managers/WindowManager.hpp"

void GuiHorizontalLayout::update_layout()
{
    update_widgets_size();
    update_widgets_position();
}

void GuiHorizontalLayout::update_widgets_size() const
{
    for (const GuiWidget::SP& widget : visible_widgets())
    {
        if (widget->get_strech() != Vector2f::Zero)
            widget->set_size(m_parent_widget->get_size() * widget->get_strech());
        else if (widget->get_pref_size_factor() != Vector2f::Zero)
            widget->set_size(WindowManager::get_size().cast<float>() / widget->get_pref_size_factor());
    }
}

void GuiHorizontalLayout::update_widgets_position() const
{
    const float total_width = compute_total_children_width_with_padding();
    float x_position_accumulated = m_parent_widget->get_position().x + m_parent_widget->get_size().x / 2.0f - total_width / 2.0f + m_offset_start_items.x;
    for (const GuiWidget::SP& widget : visible_widgets())
    {
        Vector2f new_position{};
        new_position.x = x_position_accumulated;
        switch (m_vertical_align)
        {
        case Vertical::Center:
            new_position.y = m_parent_widget->get_position().y + (m_parent_widget->get_size().y / 2.0f - widget->get_size().y / 2.0f);
            break;
        }
        widget->set_position(new_position);
        x_position_accumulated += widget->get_size().x + m_padding_between_items.x;
    }
}

float GuiHorizontalLayout::compute_total_children_width_with_padding() const
{
    float total_width = 0.0f;
    for (const GuiWidget::SP& widget : visible_widgets())
        total_width += widget->get_size().x + m_padding_between_items.x;
    return total_width - m_padding_between_items.x;
}
