#include "Managers/TimeManager.hpp"

#include <cassert>

#include <SDL.h>

TimeManager* TimeManager::s_instance = nullptr;

TimeManager::TimeManager()
{
    assert(s_instance == nullptr && "Only one instance of TimeManager can be created at a time.");
    s_instance = this;
}

void TimeManager::startFrame()
{
    m_startTime = SDL_GetTicks();
}

void TimeManager::endFrame()
{
    const uint32_t currentTime = SDL_GetTicks();
    m_deltaTime = static_cast<float>((currentTime - s_instance->m_startTime)) / 1000.0f;
    m_startTime = currentTime;
}

float TimeManager::GetDeltaTime()
{
    return s_instance->m_deltaTime;
}