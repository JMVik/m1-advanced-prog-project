#include "Engine/Scenes/Scene.hpp"

void Scene::update()
{
    for (const SceneObject::SP& scene_object : m_scene_objects)
        scene_object->update();
}

void Scene::draw()
{
    for (const SceneObject::SP& scene_object : m_scene_objects)
        scene_object->draw();
}

void Scene::on_key_pressed(const Event::KeyboardButton& event)
{
    for (const SceneObject::SP& scene_object : m_scene_objects)
        scene_object->on_key_pressed(event);
}

void Scene::on_key_released(const Event::KeyboardButton& event)
{
    for (const SceneObject::SP& scene_object : m_scene_objects)
        scene_object->on_key_released(event);
}

void Scene::on_mouse_button_down(const Event::MouseButton& event)
{
    for (const SceneObject::SP& scene_object : m_scene_objects)
        scene_object->on_mouse_button_down(event);
}

void Scene::on_mouse_button_up(const Event::MouseButton& event)
{
    for (const SceneObject::SP& scene_object : m_scene_objects)
        scene_object->on_mouse_button_up(event);
}

void Scene::on_mouse_move(const Event::MouseMove& event)
{
    for (const SceneObject::SP& scene_object : m_scene_objects)
        scene_object->on_mouse_move(event);
}

void Scene::on_mouse_wheel(const Event::MouseWheel& event)
{
    for (const SceneObject::SP& scene_object : m_scene_objects)
        scene_object->on_mouse_wheel(event);
}

void Scene::on_window_resize(const Event::WindowResize& event)
{
    for (const SceneObject::SP& scene_object : m_scene_objects)
        scene_object->on_window_resize(event);
}

void Scene::add_scene_object(const SceneObject::SP& scene_object)
{
    m_scene_objects.push_back(scene_object);
}
