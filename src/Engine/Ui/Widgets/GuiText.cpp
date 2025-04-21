#include "Engine/Ui/Widgets/GuiText.hpp"

#include "Engine/Graphics/ShapeDrawer.hpp"
#include "Engine/Managers/GuiManager.hpp"

GuiText::GuiText()
{
    m_interactable = false;
}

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

void GuiText::draw_debug()
{
    shape_drawer::draw_recti({ m_position.x, m_position.y, m_size.x, m_size.y }, m_debug_color);
}
