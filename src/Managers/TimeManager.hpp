#ifndef PROJECT_TIME_MANAGER_HPP
#define PROJECT_TIME_MANAGER_HPP

#include <chrono>

class TimeManager
{
public:
    TimeManager() = delete;

    static float get_delta_time();

private:
    static float s_delta_time;
    static std::chrono::steady_clock::time_point s_start_time;

    static void start_frame();
    static void end_frame();

    friend class Game;
};

#endif // PROJECT_TIME_MANAGER_HPP