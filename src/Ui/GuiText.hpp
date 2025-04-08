#ifndef PROJECT_GUI_TEXT_HPP
#define PROJECT_GUI_TEXT_HPP

#include "Ui/GuiWidget.hpp"
#include "Graphics/Texture.hpp"

#include <string>

class GuiText final : public GuiWidget
{
public:
    explicit GuiText(std::string text);

    void draw() override;

    [[nodiscard]] const Vector2i& get_size() const override { return m_texture->get_size(); }

    using SP = std::shared_ptr<GuiText>;

protected:
    Texture::SP m_texture = nullptr;
    std::string m_text;
};

#endif // PROJECT_GUI_TEXT_HPP