#ifndef PROJECT_TIMER_HPP
#define PROJECT_TIMER_HPP

#include <functional>

class Timer
{
public:
    Timer(float delay, std::function<void()> callback);

    void update();

private:
    float m_delay{};
    std::function<void()> m_callback;
    float m_time{};
};

#endif // PROJECT_TIMER_HPP