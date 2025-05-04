#include "PopupFactory.hpp"

PopupData PopupFactory::create_player_eliminated(const Player& player)
{
    PopupData data;
    data.message = player.name + " has been eliminated!";
    data.text_color = constants::error_text_color;
    data.background_color = constants::error_bg_color;
    data.duration_seconds = constants::default_total_duration;
    data.fade_duration = constants::default_fade_duration;
    return data;
}