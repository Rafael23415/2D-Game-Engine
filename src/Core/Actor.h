#pragma once

#include "Vector2D.h"
#include "TextureManager.h"
#include "Transform.h"
#include "Animator.h"

#include <memory>
#include <string>
#include <unordered_map>

namespace Engineering2D
{
    class Actor
    {
    public:
        Actor(std::string name, Math::Transform transform);
        Actor(std::string name, Math::Vector2D position = Math::Vector2D::zero(), float rotation = 0.0f, Math::Vector2D scale = Math::Vector2D::one());
        virtual ~Actor();

        Actor(const Actor& actor) = delete;
        Actor& operator=(const Actor& actor) = delete;

        Actor(Actor&& actor) noexcept;
        Actor& operator=(Actor&& actor) noexcept;

        
        const Math::Transform& GetTransform() const;
        const Texture* GetTexture() const;
        const Animator* GetAnimator() const;
        
        void SetPosition(const Math::Vector2D& position);
        void SetRotation(const float& rotation);
        void SetScale(const Math::Vector2D& scale);
        void SetTexture(const std::shared_ptr<Texture>& texture);
        
        virtual void Start();
        virtual void Update(double deltaTime);
        virtual void FixedUpdate(double deltaTime) = 0;
        virtual void Destroy();
        
        virtual void SetActive(bool active);
        bool HasAnimator() const;
        bool HasTexture() const;
        bool IsActive() const;
        bool IsWaitingDestroy() const;
    
    protected:
        void CreateAnimation(const std::string& name, const std::vector<int>& animation, float speed = 0) const;
        void PlayAnimation(const std::string& name) const;
        
        std::string m_name;
        Math::Transform m_transform;
        std::weak_ptr<Texture> m_texture;
        std::unique_ptr<Animator> m_animator;
        
        bool m_hasAnimator = false;
        bool m_active = true;
        bool m_waitingDestroy = false;
    };
}
