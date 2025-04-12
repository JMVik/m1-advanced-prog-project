#ifndef ENGINE_GUI_TEXT_HPP
#define ENGINE_GUI_TEXT_HPP

#include <string>

#include "Engine/Ui/GuiWidget.hpp"
#include "Engine/Graphics/Texture.hpp"
#include "Engine/Graphics/Font.hpp"
#include "Engine/Graphics/Color.hpp"

class GuiText final : public GuiWidget
{
public:
    explicit GuiText(Font::SP font, std::string text, Color text_color = {255, 255, 255, 255});

    void draw() override;

    [[nodiscard]] const Vector2i& get_size() const override { return m_texture->get_size(); }

    using SP = std::shared_ptr<GuiText>;

protected:
    std::string m_text;
    Font::SP m_font = nullptr;
    Color m_text_color;
    Texture::SP m_texture = nullptr;
};

#endif // ENGINE_GUI_TEXT_HPP