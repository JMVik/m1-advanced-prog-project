#include "Engine/Ui/GuiPanel.hpp"

bool GuiPanel::handle_on_mouse_move(const Event::MouseMove& event)
{
    m_highlighted = false;
    if (GuiWidget::handle_on_mouse_move(event))
        return true;
    if (contains(event.position.cast<float>()))
    {
        m_highlighted = true;
        return true;
    }
    return false;
}

void GuiPanel::draw()
{
    if (m_highlighted)
    {
        if (m_background_texture_highlighted)
            m_background_texture_highlighted->draw(m_position, m_size);
        else if (m_background_texture)
            m_background_texture->draw(m_position, m_size);
    }
    else
    {
        if (m_background_texture)
            m_background_texture->draw(m_position, m_size);
    }
    GuiWidget::draw();
}
