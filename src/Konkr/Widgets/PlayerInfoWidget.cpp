#include <utility>

#include "Konkr/Widgets/PlayerInfoWidget.hpp"

#include "Engine/Managers/ResourceManager.hpp"
#include "Engine/Ui/Layouts/GuiAnchorLayout.hpp"
#include "Engine/Ui/Layouts/GuiHorizontalLayout.hpp"
#include "Engine/Ui/Layouts/GuiVerticalLayout.hpp"
#include "Engine/Ui/Widgets/GuiButton.hpp"
#include "Konkr/Utils/Constants.hpp"

PlayerInfoWidget::PlayerInfoWidget()
{
    GuiPanel::set_background_color({ 0, 0, 0, 64 });

    const GuiHorizontalLayout::SP main_layout = std::make_shared<GuiHorizontalLayout>();
    main_layout->set_stretch({ 1.0f, 1.0f });
    GuiPanel::set_layout(main_layout);

    // 1st panel : Undo button
    const GuiAnchorLayout::SP undo_layout = std::make_shared<GuiAnchorLayout>();
    undo_layout->set_stretch({ 0.1f, 1.0f });
    main_layout->add_layout(undo_layout);

    const GuiButton::SP undo_button = std::make_shared<GuiButton>();
    undo_button->set_stretch({ 0.9f, 0.75f });
    undo_button->set_background_texture(ResourceManager::get_sprite(sprite_names::ui_blue_button));
    undo_button->set_background_texture_hovered(ResourceManager::get_sprite(sprite_names::ui_blue_button_hovered));
    undo_button->set_text(ResourceManager::get_font(constants::main_font), "Undo");
    undo_layout->add_widget(undo_button, Horizontal::Center, Vertical::Center);

    // 2nd panel : Player information
    const GuiVerticalLayout::SP player_info_layout = std::make_shared<GuiVerticalLayout>();
    player_info_layout->set_stretch({ 0.2f, 1.0f });
    main_layout->add_layout(player_info_layout);

    const GuiAnchorLayout::SP name_layout = std::make_shared<GuiAnchorLayout>();
    name_layout->set_stretch({ 1.0f, 0.5f });
    player_info_layout->add_layout(name_layout);

    m_name_label = std::make_shared<GuiText>();
    m_name_label->set_text(ResourceManager::get_font(constants::main_font), "Joueur");
    m_name_label->set_stretch({ 0.5f, 1.0f });
    name_layout->add_widget(m_name_label, Horizontal::Center, Vertical::Center);

    const GuiHorizontalLayout::SP money_layout = std::make_shared<GuiHorizontalLayout>();
    money_layout->set_stretch({ 0.9f, 0.5f });
    money_layout->set_padding_between_items({ 10, 0 });
    player_info_layout->add_layout(money_layout);

    m_total_money_label = std::make_shared<GuiText>();
    m_total_money_label->set_text(ResourceManager::get_font(constants::main_font), "100");
    m_total_money_label->set_stretch({ 0.45f, 1.0f });
    money_layout->add_widget(m_total_money_label);

    m_earned_money_label = std::make_shared<GuiText>();
    m_earned_money_label->set_text(ResourceManager::get_font(constants::main_font), "2");
    m_earned_money_label->set_stretch({ 0.45f, 1.0f });
    money_layout->add_widget(m_earned_money_label);

    // 3rd panel : Unit picking
    const GuiHorizontalLayout::SP unit_layout = std::make_shared<GuiHorizontalLayout>();
    unit_layout->set_stretch({ 0.6f, 1.0f });
    main_layout->add_layout(unit_layout);

    // 4th panel : End turn button
    const GuiAnchorLayout::SP end_turn_layout = std::make_shared<GuiAnchorLayout>();
    end_turn_layout->set_stretch({ 0.1f, 1.0f });
    main_layout->add_layout(end_turn_layout);

    const GuiButton::SP end_turn_button = std::make_shared<GuiButton>();
    end_turn_button->set_stretch({ 0.9f, 0.75f });
    end_turn_button->set_background_texture(ResourceManager::get_sprite(sprite_names::ui_blue_button));
    end_turn_button->set_background_texture_hovered(ResourceManager::get_sprite(sprite_names::ui_blue_button_hovered));
    end_turn_button->set_text(ResourceManager::get_font(constants::main_font), "End");
    end_turn_layout->add_widget(end_turn_button, Horizontal::Center, Vertical::Center);
}

void PlayerInfoWidget::set_player_info(const Player::SP& player) const
{
    m_name_label->set_text(ResourceManager::get_font(constants::main_font), player->m_name);
    m_total_money_label->set_text(ResourceManager::get_font(constants::main_font), std::to_string(player->m_money));
    m_earned_money_label->set_text(ResourceManager::get_font(constants::main_font), "2");
}
