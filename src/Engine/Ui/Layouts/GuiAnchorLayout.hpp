#ifndef ENGINE_GUI_ANCHOR_LAYOUT_HPP
#define ENGINE_GUI_ANCHOR_LAYOUT_HPP

#include <unordered_map>

#include "Engine/Ui/Layouts/GuiEnums.hpp"
#include "Engine/Ui/Layouts/GuiLayout.hpp"

class GuiAnchorLayout : public GuiLayout
{
public:
    void update_layout() override;

    void set_anchor(const GuiWidget::SP& widget, Horizontal horizontal_anchor, Vertical vertical_anchor);
    void set_offset_start_items(const Vector2f& offset) { m_offset_start_items = offset; }

    using SP = std::shared_ptr<GuiAnchorLayout>;

protected:
    void update_widgets_position() const;

    std::unordered_map<int, std::pair<Horizontal, Vertical>> m_widget_anchors;
    Vector2f m_offset_start_items = Vector2f::Zero;
};

#endif // ENGINE_GUI_ANCHOR_LAYOUT_HPP