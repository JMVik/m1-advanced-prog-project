#ifndef PROJECT_TIME_MANAGER_HPP
#define PROJECT_TIME_MANAGER_HPP

#include <chrono>

class TimeManager
{
public:
    static float get_delta_time();

    using UP = std::unique_ptr<TimeManager>;

private:
    TimeManager();

    float m_delta_time{};
    std::chrono::steady_clock::time_point m_start_time{};

    void start_frame();
    void end_frame();

    static TimeManager* s_instance;
    friend class Game;
};

#endif // PROJECT_TIME_MANAGER_HPP