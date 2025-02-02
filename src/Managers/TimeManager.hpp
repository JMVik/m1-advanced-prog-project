#ifndef PROJECT_TIME_MANAGER_HPP
#define PROJECT_TIME_MANAGER_HPP

#include <memory>

class TimeManager
{
public:
    static float GetDeltaTime();

    using UP = std::unique_ptr<TimeManager>;

private:
    TimeManager();

    void startFrame();
    void endFrame();

    static TimeManager* s_instance;
    float m_deltaTime{};
    uint32_t m_startTime;

    friend class Game;
};

#endif // PROJECT_TIME_MANAGER_HPP