#ifndef ENGINE_GUI_HORIZONTAL_LAYOUT_HPP
#define ENGINE_GUI_HORIZONTAL_LAYOUT_HPP

#include "Engine/Ui/Layouts/GuiLayout.hpp"
#include "Engine/Ui/Layouts/GuiEnums.hpp"

class GuiHorizontalLayout : public GuiLayout
{
public:
    void update_layout() override;

    void set_vertical_align(const Vertical align) { m_vertical_align = align; }
    void set_padding_between_items(const Vector2f& padding) { m_padding_between_items = padding; }

    using SP = std::shared_ptr<GuiHorizontalLayout>;

protected:
    void update_widgets_size() const;
    void update_widgets_position() const;
    [[nodiscard]] float compute_total_children_width_with_padding() const;

    Vertical m_vertical_align = Vertical::Center;
    Vector2f m_padding_between_items = Vector2f::Zero;
    Vector2f m_offset_start_items = Vector2f::Zero;
};

#endif // ENGINE_GUI_HORIZONTAL_LAYOUT_HPP