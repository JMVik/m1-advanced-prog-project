#include "Engine/Ui/GuiButton.hpp"

#include "Engine/Graphics/ShapeDrawer.hpp"
#include "Engine/Managers/GuiManager.hpp"

void GuiButton::set_on_click_callback(std::function<void()> callback)
{
    m_on_click_callback = std::move(callback);
}

void GuiButton::set_text(const Font::SP& font, std::string text)
{
    m_text.set_text(font, std::move(text));
}

void GuiButton::set_size(const Vector2f& size)
{
    GuiWidget::set_size(size);
    m_text.set_size(size - m_text_padding * 2.0f);
}

void GuiButton::set_position(const Vector2f& position)
{
    GuiWidget::set_position(position);
    m_text.set_position(position + m_text_padding);
}

void GuiButton::on_mouse_button_up(const Event::MouseButton& event)
{
    GuiWidget::on_mouse_button_up(event);
    if (contains(event.position.cast<float>()))
    {
        if (m_on_click_callback)
            m_on_click_callback();
        m_highlighted = false;
    }
}

void GuiButton::draw()
{
    if (!m_visible)
        return;

    GuiWidget::draw();
    if (m_highlighted)
    {
        if (m_background_texture_highlighted)
            m_background_texture_highlighted->draw(m_position, m_size);
        else
            m_background_texture->draw(m_position, m_size);
    } else if (m_background_texture)
        m_background_texture->draw(m_position, m_size);
    m_text.draw();
}

void GuiButton::draw_debug()
{
    GuiWidget::draw_debug();
    shape_drawer::draw_recti({ m_position.x, m_position.y, m_size.x, m_size.y }, m_debug_color);
    m_text.draw_debug();
}
