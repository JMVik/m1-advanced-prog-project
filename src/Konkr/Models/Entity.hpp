#ifndef ENTITY_HPP
#define ENTITY_HPP

#include "Engine/Graphics/Texture.hpp"
#include "Konkr/Utils/Constants.hpp"

class Entity {
public:
    explicit Entity(int playerId);
    virtual ~Entity() = default;

    [[nodiscard]] int getPlayerId() const { return m_playerId; }
    void setPlayerId(int playerId) { m_playerId = playerId; }

    [[nodiscard]] HexDecoration get_decoration() const { return m_decoration; }

    [[nodiscard]] virtual bool isMovable() const = 0;
    [[nodiscard]] virtual bool providesSafety() const { return false; }

    using SP = std::shared_ptr<Entity>;
    // using WP = std::weak_ptr<Entity>;

protected:
    int m_playerId;
    HexDecoration m_decoration = HexDecoration::None;
};

#endif //ENTITY_HPP
