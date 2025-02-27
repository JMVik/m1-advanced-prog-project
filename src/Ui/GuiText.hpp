#ifndef PROJECT_GUI_TEXT_HPP
#define PROJECT_GUI_TEXT_HPP

#include "Ui/GuiWidget.hpp"
#include "Utils/Sdl.hpp"

#include <string>

class GuiText : public GuiWidget
{
public:
    explicit GuiText(std::string text);
    ~GuiText() override;

    void draw() override;

    using SP = std::shared_ptr<GuiText>;
protected:
    SDL_Texture* m_texture = nullptr;
    std::string m_text;
};

#endif // PROJECT_GUI_TEXT_HPP