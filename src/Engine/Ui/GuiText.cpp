#include "Engine/Ui/GuiText.hpp"

GuiText::GuiText(Font::SP font, std::string text, const Color text_color)
    : m_text(std::move(text)), m_font(std::move(font)), m_text_color(text_color)
{
    m_texture = m_font->create_text_texture(m_text, m_text_color);
    m_size = m_texture->get_size();
}

void GuiText::draw()
{
    m_texture->draw(m_position);
}
