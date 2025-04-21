#ifndef ENGINE_GUI_VERTICAL_LAYOUT_HPP
#define ENGINE_GUI_VERTICAL_LAYOUT_HPP

#include "Engine/Ui/Layouts/GuiLayout.hpp"
#include "Engine/Ui/Layouts/GuiEnums.hpp"

class GuiVerticalLayout : public GuiLayout
{
public:
    void update_layout() override;

    void set_horizontal_align(const Horizontal align) { m_horizontal_align = align; }
    void set_padding_between_items(const Vector2f& padding) { m_padding_between_items = padding; }
    void set_vertical_start(const Vertical align) { m_vertical_start = align; }

    using SP = std::shared_ptr<GuiVerticalLayout>;

protected:
    void update_widgets_size() const;
    void update_widgets_position_top() const;
    void update_widgets_position_bottom() const;
    void update_widgets_position() const;
    [[nodiscard]] float compute_total_widgets_height_with_padding() const;

    Horizontal m_horizontal_align = Horizontal::Center;
    Vertical m_vertical_start = Vertical::Top;
    Vector2f m_padding_between_items = Vector2f::Zero;
    Vector2f m_offset_start_items = Vector2f::Zero;
};

#endif // ENGINE_GUI_VERTICAL_LAYOUT_HPP