#include "Actor.h"
#include "Debug.h"

namespace Engineering2D
{
    using namespace Math;

    Actor::Actor(std::string name, Transform transform) : m_name(name), m_transform(transform), m_active(true)
    {
        Debug::Log("Created actor: ", name);
    }
    
    Actor::Actor(std::string name, Vector2D position, float rotation, Vector2D scale) : m_name(name), m_active(true)
    {
        m_transform.position = position;
        m_transform.rotation = rotation;
        m_transform.scale = scale;
        
        Debug::Log("Created actor: ", name);
    }

    Actor::~Actor()
    {
        Debug::Log("Destroyed actor");
    }

    Actor::Actor(Actor&& actor) noexcept
    {
        m_name = actor.m_name;
        m_transform = actor.m_transform;
        m_texture = actor.m_texture;
        m_active = actor.m_active;
        m_waitingDestroy = actor.m_waitingDestroy;

        Debug::Log("Created an Actor from another actor");
    }

    Actor& Actor::operator=(Actor&& actor) noexcept
    {
        m_name = actor.m_name;
        m_transform = actor.m_transform;
        m_texture = actor.m_texture;
        m_active = actor.m_active;
        m_waitingDestroy = actor.m_waitingDestroy;
        
        return *this;
    }

    const Transform& Actor::GetTransform() const
    {
        return m_transform;
    }

    const Texture* Actor::GetTexture() const
    {
        return m_texture.lock().get();
    }

    const int& Actor::GetSpriteSheetFrame() const
    {
        return m_currentSpriteSheetFrame;
    }

    void Actor::SetPosition(const Vector2D& position)
    {
        m_transform.position = position;
    }

    void Actor::SetRotation(const float& rotation)
    {
        m_transform.rotation = rotation;
    }

    void Actor::SetScale(const Vector2D& scale)
    {
        m_transform.scale = scale;
    }
    
    void Actor::SetTexture(const std::shared_ptr<Texture>& texture)
    {
        m_texture = texture;
    }
    
    void Actor::Destroy()
    {
        m_waitingDestroy = true;
    }
    
    void Actor::SetActive(bool active)
    {
        m_active = active;
    }
    
    bool Actor::HasTexture() const
    {
        return m_texture.lock() != nullptr;
    }

    bool Actor::IsActive() const
    {
        return m_active;
    }

    bool Actor::IsWaitingDestroy() const
    {
        return m_waitingDestroy;
    }
}
