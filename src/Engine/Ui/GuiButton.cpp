#include "Engine/Ui/GuiButton.hpp"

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
    m_text.set_position(position + m_text_padding + s_text_offset_fix);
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
    GuiWidget::draw();
    if (m_highlighted)
    {
        if (m_background_texture_highlighted)
            m_background_texture_highlighted->draw(m_position, m_size);
        else
            m_background_texture->draw(m_position, m_size);
    }
    else if (m_background_texture)
        m_background_texture->draw(m_position, m_size);
    m_text.draw();
}
