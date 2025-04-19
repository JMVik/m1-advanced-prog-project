#include "Engine/Ui/GuiText.hpp"

void GuiText::set_text(const Font::SP& font, std::string text)
{
    m_text = std::move(text);
    if (m_text.empty())
        m_text_texture = nullptr;
    else
    {
        m_text_texture = font->create_text_texture(m_text, Color::White);
        m_size = m_text_texture->get_size();
    }
}

void GuiText::draw()
{
    if (m_text_texture)
        m_text_texture->draw(m_position, m_size);
}
