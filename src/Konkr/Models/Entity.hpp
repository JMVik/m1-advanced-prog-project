#ifndef KONKR_ENTITY_HPP
#define KONKR_ENTITY_HPP

#include "Engine/Graphics/Texture.hpp"
#include "Konkr/Utils/Constants.hpp"

class Entity {
public:
    explicit Entity(int playerId);
    virtual ~Entity() = default;

    [[nodiscard]] int getPlayerId() const { return m_playerId; }
    void setPlayerId(int playerId) { m_playerId = playerId; }

    [[nodiscard]] virtual HexDecoration get_decoration() const { return HexDecoration::None; }
    [[nodiscard]] virtual bool isMovable() const = 0;
    [[nodiscard]] virtual bool providesSafety() const { return false; }
    [[nodiscard]] virtual int getLevel() const = 0;

    using SP = std::shared_ptr<Entity>;
    // using WP = std::weak_ptr<Entity>;

protected:
    int m_playerId;
};

#endif // KONKR_ENTITY_HPP
