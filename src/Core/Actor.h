#pragma once

#include <memory>
#include <string>

#include "Vector2D.h"
#include "TextureManager.h"
#include "Transform.h"
#include "Animator.h"
#include "PhysicsBody.h"

namespace Engineering2D
{
    class Actor
    {
        friend class Scene;
        
    public:
        Actor(const std::string& name, const Math::Transform& transform);
        Actor(const std::string& name, const Math::Vector2D& position = Math::Vector2D::zero(), float rotation = 0.0f, const Math::Vector2D& scale = Math::Vector2D::one());
        virtual ~Actor();
        
        Actor(const Actor& actor) = delete;
        Actor& operator=(const Actor& actor) = delete;
        Actor(Actor&& actor) noexcept;
        Actor& operator=(Actor&& actor) noexcept;
        
        const Math::Transform& GetTransform() const;
        
        void SetPosition(const Math::Vector2D& position);
        void SetRotation(const float& rotation);
        void SetScale(const Math::Vector2D& scale);
        void SetTexture(const std::shared_ptr<Texture>& texture);
        
        virtual void SetActive(bool active);
        bool IsActive() const;
    
        void Destroy();
        
    protected:
        void CreateAnimation(const std::string& name, const std::vector<int>& animation, float speed = 0);
        void PlayAnimation(const std::string& name) const;
        
        virtual void OnStart() = 0;
        virtual void OnUpdate(float deltaTime) = 0;
        virtual void OnFixedUpdate( float timeStep) = 0;
        virtual void OnDestroy() = 0;
        
        std::string m_name;
        Math::Transform m_transform;
        std::weak_ptr<Texture> m_texture;
        std::unique_ptr<Animator> m_animator;
        std::weak_ptr<PhysicsBody> m_body;
        
        bool m_active = true;
        bool m_waitingDestroy = false;
        
        PhysicsAttributes m_attributes;

    private:
        void SetPhysicsBody(const std::shared_ptr<PhysicsBody>& body);
        const PhysicsAttributes& GetAttributes() const;

        const Animator* GetAnimator() const;
        bool HasAnimator() const;

        const Texture* GetTexture() const;
        bool HasTexture() const;

        void Start();
        void FixedUpdate(float timeStep);
        void Update(float deltaTime);
        bool IsWaitingDestroy() const;
    };
}
