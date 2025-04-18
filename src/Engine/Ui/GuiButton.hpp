#ifndef ENGINE_GUI_BUTTON_HPP
#define ENGINE_GUI_BUTTON_HPP

#include "Engine/Ui/GuiPanel.hpp"

#include <functional>

#include "Engine/Ui/GuiText.hpp"
#include "Engine/Graphics/Font.hpp"

class GuiButton : public GuiPanel
{
public:
    GuiButton() = default;

    void set_size(const Vector2f& size) override;
    void set_position(const Vector2f& position) override;
    void set_on_click_callback(std::function<void()> callback);
    void set_text(const Font::SP& font, std::string text);
    void set_text_padding(const Vector2f& padding) { m_text_padding = padding; }

    bool handle_on_mouse_button_up(const Event::MouseButton& event) override;

    void draw() override;

    using SP = std::shared_ptr<GuiButton>;

protected:
    std::function<void()> m_on_click_callback = nullptr;
    GuiText m_text;
    Vector2f m_text_padding{ 10.0f, 10.0f };
};

#endif // ENGINE_GUI_BUTTON_HPP