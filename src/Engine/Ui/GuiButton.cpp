#include "Engine/Ui/GuiButton.hpp"

void GuiButton::set_on_click_callback(std::function<void()> callback)
{
    m_on_click_callback = std::move(callback);
}

void GuiButton::set_text(const Font::SP& font, std::string text)
{
    m_text = std::move(text);
    if (m_text.empty())
        m_text_texture = nullptr;
    else
        m_text_texture = font->create_text_texture(m_text, Color::White);
}

bool GuiButton::handle_on_mouse_button_up(const Event::MouseButton& event)
{
    if (contains(event.position.cast<float>()))
    {
        if (m_on_click_callback)
            m_on_click_callback();
        return true;
    }
    return false;
}

void GuiButton::draw()
{
    GuiPanel::draw();
    if (m_text_texture)
        m_text_texture->draw(m_position + m_size / 2.0f - m_text_texture->get_size() / 2.0f);
}
