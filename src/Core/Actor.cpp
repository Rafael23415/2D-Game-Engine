#include "Actor.h"
#include "Debug.h"

namespace Engineering2D
{
    using namespace Math;

    Actor::Actor(const std::string& name, const Transform& transform) : m_name(name), m_transform(transform), m_active(true)
    {
        m_attributes.transform = m_transform;
        
        Debug::Log("Created actor: ", name);
    }
    
    Actor::Actor(const std::string& name, const Vector2D& position, float rotation, const Vector2D& scale) : m_name(name), m_active(true)
    {
        m_transform.position = position;
        m_transform.rotation = rotation;
        m_transform.scale = scale;
        
        m_attributes.transform = m_transform;
        
        Debug::Log("Created actor: ", name);
    }
    
    Actor::~Actor()
    {
        Debug::Log("Destroyed actor: ", m_name);
    }

    Actor::Actor(Actor&& actor) noexcept
    {
        m_name = actor.m_name;
        m_transform = actor.m_transform;
        m_texture = std::move(actor.m_texture);
        m_animator = std::move(actor.m_animator);
        m_active = actor.m_active;
        m_waitingDestroy = actor.m_waitingDestroy;
        m_attributes = actor.m_attributes;
        m_body = std::move(actor.m_body);
        
        Debug::Log("Created an Actor from another actor");
    }

    Actor& Actor::operator=(Actor&& actor) noexcept
    {
        m_name = actor.m_name;
        m_transform = actor.m_transform;
        m_texture = std::move(actor.m_texture);
        m_animator = std::move(actor.m_animator);
        m_active = actor.m_active;
        m_waitingDestroy = actor.m_waitingDestroy;
        m_attributes = actor.m_attributes;
        m_body = std::move(actor.m_body);
        
        return *this;
    }
    
    const Transform& Actor::GetTransform() const
    {
        return m_transform;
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

    void Actor::SetActive(bool active)
    {
        m_active = active;
    }

    bool Actor::IsActive() const
    {
        return m_active;
    }

    void Actor::Destroy()
    {
        if (m_waitingDestroy) return;
        
        m_waitingDestroy = true;
        m_body.reset();
        OnDestroy();
    }
    
    void Actor::CreateAnimation(const std::string& name, const std::vector<int>& animation, float speed)
    {
        if (!m_animator)
        {
            m_animator = std::make_unique<Animator>();
        }
        
        m_animator->CreateAnimation(name, animation, speed);
    }

    void Actor::PlayAnimation(const std::string& name) const
    {
        if (m_animator)
        {
            m_animator->PlayAnimation(name);
        }
        else
        {
            Debug::LogWarning("Trying to play animation in actor with no animator. Before Actor::Start(), try setting m_hasAnimator = true");
        }
    }

    void Actor::SetPhysicsBody(const std::shared_ptr<PhysicsBody>& body)
    {
        m_body = body;
    }
    
    const PhysicsAttributes& Actor::GetAttributes() const
    {
        return m_attributes;
    }
    
    const Animator* Actor::GetAnimator() const
    {
        return m_animator.get();
    }

    bool Actor::HasAnimator() const
    {
        return m_animator != nullptr;
    }

    const Texture* Actor::GetTexture() const
    {
        return m_texture.lock().get();
    }

    bool Actor::HasTexture() const
    {
        return m_texture.lock() != nullptr;
    }

    void Actor::Start()
    {
        OnStart();
    }

    void Actor::FixedUpdate(float timeStep)
    {
        Vector2D position = m_body.lock()->GetTransform().position;

        if(HasTexture())
        {
            Vector2DInt frameSize = m_texture.lock()->GetFrameSize();
            Vector2D floatFrameSize = Vector2D{ (float)frameSize.x, (float)frameSize.y };
            m_transform.position = position * floatFrameSize;
        }
        else
        {
            m_transform.position = position;
        }

        m_transform.rotation = m_body.lock()->GetTransform().rotation;
        
        OnFixedUpdate(timeStep);
    }

    void Actor::Update(float deltaTime)
    {
        if (m_animator)
        {
            m_animator->Update(deltaTime);
        }
        
        OnUpdate(deltaTime);
    }
    
    bool Actor::IsWaitingDestroy() const
    {
        return m_waitingDestroy;
    }
}
