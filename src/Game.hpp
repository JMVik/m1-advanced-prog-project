#ifndef PROJECT_GAME_HPP
#define PROJECT_GAME_HPP

class Game 
{
public:
    Game();
    ~Game();
    Game(const Game&) = delete;
    Game(Game&&) = delete;
    Game& operator=(const Game&) = delete;
    Game& operator=(Game&&) = delete;

    [[nodiscard]] int run() const;

private:
    bool m_is_init = false;
};

#endif // PROJECT_GAME_HPP