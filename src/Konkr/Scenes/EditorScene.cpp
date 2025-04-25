#include "Konkr/Scenes/EditorScene.hpp"

#include "Engine/Managers/ResourceManager.hpp"
#include "Engine/Managers/SceneManager.hpp"
#include "Konkr/IO/MapFile.hpp"
#include "Konkr/Utils/Constants.hpp"
#include "Konkr/Widgets/PauseMenu.hpp"

void EditorScene::init()
{
    setup_ui();
    m_map = create_scene_object<Map>();
    m_editor_manager = create_scene_object<EditorManager>(m_map, m_editor_widget);
}

void EditorScene::on_enter()
{
    Scene::on_enter();
    m_pause_menu->hide();
    m_editor_menu->show();
    if (!SceneManager::get_scene_data<bool>(constants::menu_map_new))
        m_map->set_map(map_file::read_map(SceneManager::get_scene_data<std::string>(constants::menu_map_selected)));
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

    const GuiAnchorLayout::SP editor_menu_layout = create_layout<GuiAnchorLayout>();
    editor_menu_layout->set_stretch({ 1.0f, 1.0f });
    m_editor_menu->set_layout(editor_menu_layout);

    // TOP PANEL
    const GuiPanel::SP top_panel = create_widget<GuiPanel>();
    top_panel->set_stretch({ 1.0f, 0.075f });
    editor_menu_layout->add_widget(top_panel, Horizontal::Center, Vertical::Top);

    const GuiHorizontalLayout::SP editor_top_layout = create_layout<GuiHorizontalLayout>();
    editor_top_layout->set_stretch({ 1.0f, 1.0f });
    editor_top_layout->set_horizontal_start(Horizontal::Left);
    editor_top_layout->set_offset_start_items({ 20, 0 });
    top_panel->set_layout(editor_top_layout);

    const GuiButton::SP settings_button = create_widget<GuiButton>();
    settings_button->set_background_texture(ResourceManager::get_sprite(sprite_names::ui_gearwheel));
    settings_button->set_background_texture_hovered(ResourceManager::get_sprite(sprite_names::ui_gearwheel_hovered));
    settings_button->set_pref_size({ 32, 32 });
    settings_button->set_on_click_callback([this] { m_pause_menu->toggle_pause_menu(); });
    editor_top_layout->add_widget(settings_button);

    // BOTTOM PANEL
    m_editor_widget = create_widget<EditorWidget>();
    editor_menu_layout->add_widget(m_editor_widget, Horizontal::Center, Vertical::Bottom);

    m_pause_menu->set_associated_widget(m_editor_menu);
}