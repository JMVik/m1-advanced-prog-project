#include "Managers/TimeManager.hpp"

float TimeManager::s_delta_time = 0.0f;
std::chrono::steady_clock::time_point TimeManager::s_start_time = {};

void TimeManager::start_frame()
{
    s_start_time = std::chrono::steady_clock::now();
}

void TimeManager::end_frame()
{
    const std::chrono::steady_clock::time_point current_time = std::chrono::steady_clock::now();
    s_delta_time = std::chrono::duration<float>(current_time - s_start_time).count();
}

float TimeManager::get_delta_time()
{
    return s_delta_time;
}
