#ifndef ENGINE_GUI_PANEL_HPP
#define ENGINE_GUI_PANEL_HPP

#include "Engine/Ui/GuiWidget.hpp"
#include "Engine/Graphics/Texture.hpp"

class GuiPanel : public GuiWidget
{
public:
    GuiPanel() = default;

    virtual void set_background_texture(Texture::SP texture) { m_background_texture = std::move(texture); }
    virtual void set_background_texture_highlighted(Texture::SP sp) { m_background_texture_highlighted = std::move(sp); }
    bool handle_on_mouse_move(const Event::MouseMove& event) override;

    void draw() override;

    using SP = std::shared_ptr<GuiPanel>;

protected:
    Texture::SP m_background_texture = nullptr;
    Texture::SP m_background_texture_highlighted = nullptr;
    bool m_highlighted = false;
};

#endif // ENGINE_GUI_PANEL_HPP