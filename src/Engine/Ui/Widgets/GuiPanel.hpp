#ifndef ENGINE_GUI_PANEL_HPP
#define ENGINE_GUI_PANEL_HPP

#include "Engine/Ui/Widgets/GuiWidget.hpp"
#include "Engine/Graphics/Texture.hpp"

class GuiPanel : public GuiWidget
{
public:
    GuiPanel();

    virtual void set_background_texture(Texture::SP texture) { m_background_texture = std::move(texture); }

    void draw() override;
    void draw_debug() override;

    using SP = std::shared_ptr<GuiPanel>;

protected:
    Texture::SP m_background_texture = nullptr;
};

#endif // ENGINE_GUI_PANEL_HPP