#include "Engine/Ui/GuiPanel.hpp"

void GuiPanel::draw()
{
    if (m_background_texture)
        m_background_texture->draw(m_position, m_size);    
    GuiWidget::draw();
}