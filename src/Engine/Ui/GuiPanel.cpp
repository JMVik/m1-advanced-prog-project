#include "Engine/Ui/GuiPanel.hpp"

GuiPanel::GuiPanel()
{
    m_interactable = false;
}

void GuiPanel::draw()
{
    if (m_background_texture)
        m_background_texture->draw(m_position, m_size);
    GuiWidget::draw();
}
