#include "Konkr/Scenes/EditorScene.hpp"

#include "Engine/Managers/ResourceManager.hpp"
#include "Engine/Managers/SceneManager.hpp"
#include "Konkr/Utils/Constants.hpp"
#include "Konkr/Widgets/PauseMenu.hpp"

void EditorScene::init()
{
    setup_ui();
    m_map = create_scene_object<Map>();
    m_editor_manager = create_scene_object<EditorManager>(m_map);
}

void EditorScene::on_enter()
{
    Scene::on_enter();
    m_pause_menu->hide();
    m_editor_menu->show();
}

void EditorScene::on_key_pressed(const Event::KeyboardButton& event)
{
    Scene::on_key_pressed(event);
    if (event.key == Keyboard::Key::Escape)
        m_pause_menu->toggle_pause_menu();
}

void EditorScene::setup_ui()
{
    const GuiVerticalLayout::SP main_layout = create_layout<GuiVerticalLayout>();
    init_pause_menu(main_layout);
    init_editor_ui(main_layout);
    set_layout(main_layout);
}

void EditorScene::init_pause_menu(const GuiVerticalLayout::SP& main_layout)
{
    m_pause_menu = create_widget<PauseMenu>();
    main_layout->add_widget(m_pause_menu);
}

void EditorScene::init_editor_ui(const GuiVerticalLayout::SP& main_layout)
{
    m_editor_menu = create_widget<GuiPanel>();
    m_editor_menu->set_stretch({ 1.0f, 1.0f });
    main_layout->add_widget(m_editor_menu);

    const GuiVerticalLayout::SP game_editor_layout = create_layout<GuiVerticalLayout>();
    game_editor_layout->set_stretch({ 1.0f, 1.0f });
    m_editor_menu->set_layout(game_editor_layout);

    const GuiPanel::SP top_panel = create_widget<GuiPanel>();
    top_panel->set_stretch({ 1.0f, 0.075f });
    game_editor_layout->add_widget(top_panel);

    const GuiHorizontalLayout::SP game_editor_top_layout = create_layout<GuiHorizontalLayout>();
    game_editor_top_layout->set_stretch({ 1.0f, 1.0f });
    game_editor_top_layout->set_horizontal_start(Horizontal::Left);
    game_editor_top_layout->set_offset_start_items({ 20, 0 });
    top_panel->set_layout(game_editor_top_layout);

    const GuiButton::SP settings_button = create_widget<GuiButton>();
    settings_button->set_background_texture(ResourceManager::get_sprite(sprite_names::ui_gearwheel));
    settings_button->set_background_texture_hovered(ResourceManager::get_sprite(sprite_names::ui_gearwheel_hovered));
    settings_button->set_pref_size({ 32, 32 });
    settings_button->set_on_click_callback([this] { m_pause_menu->toggle_pause_menu(); });
    game_editor_top_layout->add_widget(settings_button);

    const GuiPanel::SP middle_panel = create_widget<GuiPanel>();
    middle_panel->set_stretch({ 1.0f, 0.825f });
    game_editor_layout->add_widget(middle_panel);

    const GuiPanel::SP bottom_panel = create_widget<GuiPanel>();
    bottom_panel->set_background_color({ 0, 0, 0, 64 });
    bottom_panel->set_stretch({ 1.0f, 0.1f });
    game_editor_layout->add_widget(bottom_panel);

    m_pause_menu->set_associated_widget(m_editor_menu);
}