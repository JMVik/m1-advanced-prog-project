#ifndef KONKR_PLAYER_INFO_WIDGET_HPP
#define KONKR_PLAYER_INFO_WIDGET_HPP

#include "Engine/Ui/Widgets/GuiPanel.hpp"
#include "Engine/Ui/Widgets/GuiText.hpp"
#include "Konkr/Models/Player.hpp"

class PlayerInfoWidget final : public GuiPanel
{
public:
    PlayerInfoWidget();

    void set_player_info(const Player::SP &player) const;

    using SP = std::shared_ptr<PlayerInfoWidget>;

private:
    GuiText::SP m_name_label;
    GuiText::SP m_total_money_label;
    GuiText::SP m_earned_money_label;
};

#endif // KONKR_PLAYER_INFO_WIDGET_HPP
