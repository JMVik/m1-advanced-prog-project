#ifndef ENGINE_GUI_BUTTON_HPP
#define ENGINE_GUI_BUTTON_HPP

#include "Engine/Ui/GuiPanel.hpp"

#include <functional>

#include "Engine/Graphics/Font.hpp"

class GuiButton : public GuiPanel
{
public:
    GuiButton() = default;

    void set_on_click_callback(std::function<void()> callback);
    void set_text(const Font::SP& font, std::string text);

    bool handle_on_mouse_button_up(const Event::MouseButton& event) override;

    void draw() override;

    using SP = std::shared_ptr<GuiButton>;

private:
    std::function<void()> m_on_click_callback = nullptr;
    std::string m_text;
    Texture::SP m_text_texture = nullptr;
};

#endif // ENGINE_GUI_BUTTON_HPP