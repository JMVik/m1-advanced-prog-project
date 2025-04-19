#ifndef ENGINE_GUI_TEXT_HPP
#define ENGINE_GUI_TEXT_HPP

#include <string>

#include "Engine/Ui/GuiWidget.hpp"
#include "Engine/Graphics/Texture.hpp"
#include "Engine/Graphics/Font.hpp"
#include "Engine/Graphics/Color.hpp"

class GuiText : public GuiWidget
{
public:
    GuiText() = default;

    using SP = std::shared_ptr<GuiText>;

    void set_text(const Font::SP& font, std::string text);

    void draw() override;
    void draw_debug() override;

protected:
    std::string m_text;
    Color m_text_color;
    Texture::SP m_text_texture = nullptr;
};

#endif // ENGINE_GUI_TEXT_HPP