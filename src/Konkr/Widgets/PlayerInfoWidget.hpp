#ifndef KONKR_PLAYER_INFO_WIDGET_HPP
#define KONKR_PLAYER_INFO_WIDGET_HPP

#include <functional>
#include <typeindex>

#include "Engine/Ui/Widgets/GuiPanel.hpp"
#include "Engine/Ui/Widgets/GuiText.hpp"
#include "Konkr/Models/Player.hpp"

class PlayerInfoWidget final : public GuiPanel
{
public:
    PlayerInfoWidget();

    void set_player_info(const Player::SP &player);

    void set_on_unit_selected_callback(std::function<void(std::type_index)> callback) { m_on_unit_selected_callback = std::move(callback); }

    template<typename T>
    void select_unit_type() const
    {
        if (m_on_unit_selected_callback)
            m_on_unit_selected_callback(std::type_index(typeid(T)));
    }

    void end_turn_callback(std::function<void()> callback) { m_end_turn_callback = std::move(callback); }

    void send_end_turn_callback() const
    {
        if (m_end_turn_callback)
            m_end_turn_callback();
    }

    using SP = std::shared_ptr<PlayerInfoWidget>;

private:
    Color m_background_color = { 0, 0, 0, 64 };

    GuiText::SP m_name_label;
    GuiText::SP m_total_money_label;
    GuiText::SP m_earned_money_label;

    std::function<void(std::type_index)> m_on_unit_selected_callback = nullptr;
    std::function<void()> m_end_turn_callback = nullptr;
};

#endif // KONKR_PLAYER_INFO_WIDGET_HPP
