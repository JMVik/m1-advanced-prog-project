#ifndef ENGINE_GUI_WIDGET_HPP
#define ENGINE_GUI_WIDGET_HPP

#include <memory>
#include <vector>
#include <ranges>

#include "Engine/Events/Event.hpp"
#include "Engine/Graphics/Color.hpp"
#include "Engine/Math/Math.hpp"
#include "Engine/Ui/GuiEnums.hpp"

class GuiWidget
{
public:
    GuiWidget();
    virtual ~GuiWidget() = default;
    GuiWidget(const GuiWidget&) = delete;
    GuiWidget& operator=(const GuiWidget&) = delete;
    GuiWidget(const GuiWidget&&) = delete;
    GuiWidget& operator=(const GuiWidget&&) = delete;

    using SP = std::shared_ptr<GuiWidget>;

    virtual void set_position(const Vector2f& position);
    virtual void set_anchor(const VerticalAnchor vertical, const HorizontalAnchor horizontal) { m_vertical_align = vertical; m_horizontal_align = horizontal; }
    virtual void set_vertical_anchor(const VerticalAnchor vertical) { m_vertical_align = vertical; }
    virtual void set_horizontal_anchor(const HorizontalAnchor horizontal) { m_horizontal_align = horizontal; }
    virtual void set_align_items(const AlignItems alignment) { m_align_items = alignment; }
    virtual void set_pref_size(const Vector2f& size);
    virtual void set_size(const Vector2f& size);
    virtual void set_stretch(const Vector2f& stretch_size) { m_stretch_size = stretch_size; }
    virtual void set_vertical_stretch_size(const float stretch_size) { m_stretch_size.y = stretch_size; }
    virtual void set_horizontal_stretch_size(const float stretch_size) { m_stretch_size.x = stretch_size; }
    virtual void set_padding_between_items(const Vector2f& padding_between_items) { m_padding_between_items = padding_between_items; }
    virtual void set_offset_start_items(const Vector2f& offset_start_items) { m_offset_start_items = offset_start_items; }
    virtual void set_visible(bool visible);
    [[nodiscard]] virtual const Vector2f& get_position() const { return m_position; }
    [[nodiscard]] virtual const Vector2f& get_size() const { return m_size; }
    [[nodiscard]] virtual bool contains(const Vector2f& point) const;
    [[nodiscard]] virtual bool is_on_interactable_element(const Vector2f& point) const;
    [[nodiscard]] virtual bool is_visible() const { return m_visible; }

    virtual void on_mouse_move(const Event::MouseMove& event);
    virtual void on_mouse_button_down(const Event::MouseButton& event);
    virtual void on_mouse_button_up(const Event::MouseButton& event);

    void add_widget(const SP& widget);

    virtual void draw();
    virtual void draw_debug();

protected:
    [[nodiscard]] auto visible_children() const { return m_children | std::views::filter([](const SP& widget) { return widget->m_visible; }); }

    Vector2f m_position;
    Vector2f m_size;
    Vector2f m_size_factor = Vector2f::Zero;
    Vector2f m_stretch_size = Vector2f::Zero;
    Vector2f m_padding_between_items = Vector2f::Zero;
    Vector2f m_offset_start_items = Vector2f::Zero;
    bool m_interactable = true;
    bool m_highlighted = false;
    bool m_visible = true;
    std::vector<SP> m_children;
    GuiWidget* m_parent = nullptr;
    VerticalAnchor m_vertical_align = VerticalAnchor::Top;
    HorizontalAnchor m_horizontal_align = HorizontalAnchor::Left;
    AlignItems m_align_items = AlignItems::None;
    Color m_debug_color;

private:
    void update_children_size() const;
    [[nodiscard]] float compute_total_children_height() const;
    [[nodiscard]] float compute_total_children_width() const;
    void update_children_position() const;
    void update_children_size_and_position() const;
};

#endif // ENGINE_GUI_WIDGET_HPP