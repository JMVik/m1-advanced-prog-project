#ifndef PROJECT_GUI_TEXT_HPP
#define PROJECT_GUI_TEXT_HPP

#include "Ui/GuiWidget.hpp"
#include "Utils/Sdl.hpp"

#include <string>

class GuiText final : public GuiWidget
{
public:
    explicit GuiText(std::string text);
    ~GuiText() override;
    GuiText(const GuiText&) = delete;
    GuiText& operator=(const GuiText&) = delete;
    GuiText(const GuiText&&) = delete;
    GuiText& operator=(const GuiText&&) = delete;

    void draw() override;

    using SP = std::shared_ptr<GuiText>;

protected:
    SDL_Texture* m_texture = nullptr;
    std::string m_text;
};

#endif // PROJECT_GUI_TEXT_HPP