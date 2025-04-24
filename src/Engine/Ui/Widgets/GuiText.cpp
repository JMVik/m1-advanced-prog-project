#include "Engine/Ui/Widgets/GuiText.hpp"

#include "Engine/Graphics/ShapeDrawer.hpp"
#include "Engine/Managers/GuiManager.hpp"
#include "Engine/Utils/Logs.hpp"

GuiText::GuiText()
{
    m_interactable = false;
}

void GuiText::set_size(const Vector2f& size)
{
    GuiWidget::set_size(size);
    if (m_text_texture)
    {
        const float factor = m_text_texture->get_size().x / m_text_texture->get_size().y;
        const float target_x = size.y * factor;
        if (target_x <= size.x)
        {
            m_text_size.x = target_x;
            m_text_size.y = size.y;
        }
        else
        {
            m_text_size.x = size.x;
            m_text_size.y = size.x / factor;
        }
    }
}

void GuiText::set_position(const Vector2f& position)
{
    GuiWidget::set_position(position);
    m_text_position.y = position.y;
    switch (m_horizontal_start)
    {
    case Horizontal::Left:
        m_text_position.x = position.x;
        break;
    case Horizontal::Center:
        m_text_position.x = position.x + (m_size.x - m_text_size.x) / 2.0f;
        break;
    case Horizontal::Right:
        m_text_position.x = position.x + m_size.x - m_text_size.x;
        break;
    }
    if (m_text_size.y < m_size.y)
        m_text_position.y += (m_size.y - m_text_size.y) / 2.0f;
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
    if (!m_visible)
        return;

    if (m_text_texture)
        m_text_texture->draw(m_text_position, m_text_size);
}

void GuiText::draw_debug()
{
    if (!m_visible)
        return;

    shape_drawer::draw_recti({ m_position.x, m_position.y, m_size.x, m_size.y }, m_debug_color);
}
