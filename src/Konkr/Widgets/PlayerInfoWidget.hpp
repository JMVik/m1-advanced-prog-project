#ifndef KONKR_PLAYER_INFO_WIDGET_HPP
#define KONKR_PLAYER_INFO_WIDGET_HPP

#include <functional>
#include <cstdint>

#include "Engine/Ui/Widgets/GuiButton.hpp"
#include "Engine/Ui/Widgets/GuiPanel.hpp"
#include "Engine/Ui/Widgets/GuiText.hpp"
#include "Konkr/Models/Player.hpp"

enum class EntityType : std::uint8_t
{
    Unknown,
    Villager,
    Soldier,
    Knight,
    Tower,
    Castle
};

struct PlayerInfoSettings
{
    Player::SP player;
    std::vector<EntityType> not_buyable_entities;
};

class PlayerInfoWidget final : public GuiPanel
{
public:
    PlayerInfoWidget();

    void set_player_info(const PlayerInfoSettings& player_info);

    /// <summary>
    /// Set the callback for when a unit is selected i.e. when the user left-click on a unit button.
    /// </summary>
    void set_on_unit_selected_callback(std::function<void(EntityType)> callback) { m_on_unit_selected_callback = std::move(callback); }
    void set_end_turn_callback(std::function<void()> callback) { m_end_turn_callback = std::move(callback); }

    void select_unit_type(EntityType type) const;
    void send_end_turn_callback() const;

    using SP = std::shared_ptr<PlayerInfoWidget>;

private:
    GuiText::SP m_name_label;
    GuiText::SP m_total_money_label;
    GuiText::SP m_earned_money_label;

    std::function<void(EntityType)> m_on_unit_selected_callback = nullptr;
    std::function<void()> m_end_turn_callback = nullptr;

    GuiButton::SP m_villager_button;
    GuiButton::SP m_soldier_button;
    GuiButton::SP m_knight_button;
    GuiButton::SP m_tower_button;
};

#endif // KONKR_PLAYER_INFO_WIDGET_HPP
