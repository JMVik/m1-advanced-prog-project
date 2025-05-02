#include "Konkr/Widgets/PlayerInfoWidget.hpp"

#include "Engine/Managers/ResourceManager.hpp"
#include "Engine/Ui/Layouts/GuiAnchorLayout.hpp"
#include "Engine/Ui/Layouts/GuiHorizontalLayout.hpp"
#include "Engine/Ui/Layouts/GuiVerticalLayout.hpp"
#include "Engine/Ui/Widgets/GuiButton.hpp"
#include "Engine/Utils/Logs.hpp"
#include "Konkr/Utils/Constants.hpp"

PlayerInfoWidget::PlayerInfoWidget()
{
    GuiPanel::set_background_color(m_background_color);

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
    undo_button->set_text("Undo");
    undo_layout->add_widget(undo_button, Horizontal::Center, Vertical::Center);

    // 2nd panel : Player information
    const GuiVerticalLayout::SP player_info_layout = std::make_shared<GuiVerticalLayout>();
    player_info_layout->set_stretch({ 0.2f, 1.0f });
    main_layout->add_layout(player_info_layout);

    const GuiAnchorLayout::SP name_layout = std::make_shared<GuiAnchorLayout>();
    name_layout->set_stretch({ 1.0f, 0.5f });
    player_info_layout->add_layout(name_layout);

    m_name_label = std::make_shared<GuiText>();
    m_name_label->set_text("Player");
    m_name_label->set_stretch({ 0.5f, 1.0f });
    name_layout->add_widget(m_name_label, Horizontal::Center, Vertical::Center);

    const GuiHorizontalLayout::SP money_layout = std::make_shared<GuiHorizontalLayout>();
    money_layout->set_stretch({ 0.9f, 0.5f });
    money_layout->set_padding_between_items({ 10, 0 });
    player_info_layout->add_layout(money_layout);

    m_total_money_label = std::make_shared<GuiText>();
    m_total_money_label->set_text("100");
    m_total_money_label->set_stretch({ 0.45f, 1.0f });
    money_layout->add_widget(m_total_money_label);

    m_earned_money_label = std::make_shared<GuiText>();
    m_earned_money_label->set_text("2");
    m_earned_money_label->set_stretch({ 0.45f, 1.0f });
    money_layout->add_widget(m_earned_money_label);

    // 3rd panel : Unit picking
    const GuiHorizontalLayout::SP unit_layout = std::make_shared<GuiHorizontalLayout>();
    unit_layout->set_stretch({ 0.6f, 1.0f });
    unit_layout->set_padding_between_items({ 10, 0 });
    main_layout->add_layout(unit_layout);

    m_villager_button = std::make_shared<GuiButton>();
    m_villager_button->set_stretch({ 0.075f, 0.8f });
    m_villager_button->set_background_texture(ResourceManager::get_sprite(sprite_names::villager));
    m_villager_button->set_on_click_callback([this] { select_unit_type(EntityType::Villager); });
    unit_layout->add_widget(m_villager_button);

    m_soldier_button = std::make_shared<GuiButton>();
    m_soldier_button->set_stretch({ 0.075f, 0.8f });
    m_soldier_button->set_background_texture(ResourceManager::get_sprite(sprite_names::soldier));
    m_soldier_button->set_on_click_callback([this] { select_unit_type(EntityType::Soldier); });
    unit_layout->add_widget(m_soldier_button);

    m_knight_button = std::make_shared<GuiButton>();
    m_knight_button->set_stretch({ 0.075f, 0.8f });
    m_knight_button->set_background_texture(ResourceManager::get_sprite(sprite_names::knight));
    m_knight_button->set_on_click_callback([this] { select_unit_type(EntityType::Knight); });
    unit_layout->add_widget(m_knight_button);

    m_tower_button = std::make_shared<GuiButton>();
    m_tower_button->set_stretch({ 0.075f, 0.8f });
    m_tower_button->set_background_texture(ResourceManager::get_sprite(sprite_names::tower1));
    m_tower_button->set_on_click_callback([this] { select_unit_type(EntityType::Tower); });
    unit_layout->add_widget(m_tower_button);

    // 4th panel : End turn button
    const GuiAnchorLayout::SP end_turn_layout = std::make_shared<GuiAnchorLayout>();
    end_turn_layout->set_stretch({ 0.1f, 1.0f });
    main_layout->add_layout(end_turn_layout);

    const GuiButton::SP end_turn_button = std::make_shared<GuiButton>();
    end_turn_button->set_stretch({ 0.9f, 0.75f });
    end_turn_button->set_background_texture(ResourceManager::get_sprite(sprite_names::ui_blue_button));
    end_turn_button->set_background_texture_hovered(ResourceManager::get_sprite(sprite_names::ui_blue_button_hovered));
    end_turn_button->set_text("End");
    end_turn_button->set_on_click_callback([this] { send_end_turn_callback(); });
    end_turn_layout->add_widget(end_turn_button, Horizontal::Center, Vertical::Center);
}

void PlayerInfoWidget::set_player_info(const PlayerInfoSettings& player_info)
{
    m_background_color = player_info.player->color;
    m_background_color.a = 64;

    m_name_label->set_text(player_info.player->name);
    m_total_money_label->set_text(std::to_string(player_info.player->money));
    m_earned_money_label->set_text(std::to_string(player_info.player->money_per_turn));

    m_villager_button->set_background_texture(ResourceManager::get_sprite(sprite_names::villager));
    m_villager_button->set_on_click_callback([this] { select_unit_type(EntityType::Villager); });

    m_soldier_button->set_background_texture(ResourceManager::get_sprite(sprite_names::soldier));
    m_soldier_button->set_on_click_callback([this] { select_unit_type(EntityType::Soldier); });

    m_knight_button->set_background_texture(ResourceManager::get_sprite(sprite_names::knight));
    m_knight_button->set_on_click_callback([this] { select_unit_type(EntityType::Knight); });

    m_tower_button->set_background_texture(ResourceManager::get_sprite(sprite_names::tower1));
    m_tower_button->set_on_click_callback([this] { select_unit_type(EntityType::Tower); });

    for (const EntityType& entity : player_info.not_buyable_entities)
    {
        switch (entity)
        {
            case EntityType::Villager:
                m_villager_button->set_background_texture(ResourceManager::get_sprite(sprite_names::tile0));
                m_villager_button->set_on_click_callback([]{});
                break;
            case EntityType::Soldier:
                m_soldier_button->set_background_texture(ResourceManager::get_sprite(sprite_names::tile0));
                m_soldier_button->set_on_click_callback([]{});
                break;
            case EntityType::Knight:
                m_knight_button->set_background_texture(ResourceManager::get_sprite(sprite_names::tile0));
                m_knight_button->set_on_click_callback([]{});
                break;
            case EntityType::Tower:
                m_tower_button->set_background_texture(ResourceManager::get_sprite(sprite_names::tile0));
                m_tower_button->set_on_click_callback([]{});
                break;
        }
    }
}

void PlayerInfoWidget::select_unit_type(const EntityType type) const
{
    if (m_on_unit_selected_callback)
        m_on_unit_selected_callback(type);
}

void PlayerInfoWidget::send_end_turn_callback() const
{
    if (m_end_turn_callback)
        m_end_turn_callback();
}
