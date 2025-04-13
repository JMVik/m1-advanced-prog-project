#ifndef ENGINE_TIME_MANAGER_HPP
#define ENGINE_TIME_MANAGER_HPP

#include <chrono>

class TimeManager
{
public:
    TimeManager();

    static float get_delta_time();

    void start_frame();
    void end_frame();

    using UP = std::unique_ptr<TimeManager>;

private:
    float m_delta_time{};
    std::chrono::steady_clock::time_point m_start_time{};

    static TimeManager* s_instance;
};

#endif // ENGINE_TIME_MANAGER_HPP