#include "Animator.h"

#include <functional>

#include "Debug.h"

namespace Engineering2D
{
    // ---------------------------------------------------------
    // Animation
    // ---------------------------------------------------------
    
    bool Animation::operator==(const Animation& anim) const
    {
        if (this->frames.size() != anim.frames.size())
        {
            return false;
        }
    
        for (auto i = 0; i != this->frames.size(); ++i)
        {
            if (this->frames[i] != anim.frames[i])
            {
                return false;
            }
        }
    
        return true;
    }

    bool Animation::operator!=(const Animation& anim) const
    {
        return !(*this == anim);
    }
    
    // ---------------------------------------------------------
    // Animator
    // ---------------------------------------------------------

    Animator::Animator(const std::weak_ptr<Texture>& texture) : m_texture(texture)
    {
    }

    Animator::Animator(Animator&& anim) noexcept
    {
        m_texture = std::move(anim.m_texture);
        m_animations = anim.m_animations;
        m_currentAnimation = m_animations.begin()->second;
    }

    Animator& Animator::operator=(Animator&& anim) noexcept
    {
        m_texture = std::move(anim.m_texture);
        m_animations = anim.m_animations;
        m_currentAnimation = m_animations.begin()->second;

        return *this;
    }

    void Animator::CreateAnimation(const std::string& name, const std::vector<int>& animation, float speed)
    {
        for (auto frame : animation)
        {
            if (frame >= m_texture.lock()->GetTiling().x * m_texture.lock()->GetTiling().y || frame < 0)
            {
                Debug::LogWarning("Frame number in '", name, "' animation is out of bounds: ", frame);
                break;
            }
        }
        
        m_animations[name] = std::make_shared<Animation>(animation, speed);
        
        if (m_currentAnimation.lock() == nullptr)
        {
            m_currentAnimation = m_animations.begin()->second;
        }
    }
    
    void Animator::PlayAnimation(const std::string& name)
    {
        if (const auto it = m_animations.find(name) ; it != m_animations.end())
        {
            if (it->second != m_currentAnimation.lock())
            {
                m_currentAnimation = it->second;
                m_currentAnimationIndex = 0;
            }
        }
        else
        {
            Debug::LogWarning("Animation not found: ", name);
        }
    }
    
    const int& Animator::GetSpriteSheetFrame() const
    {
        return m_currentFrame;
    }
    
    void Animator::Update(float deltaTime)
    {
        if (m_currentAnimation.lock() != nullptr)
        {
            m_timePassed += deltaTime;
            
            while (m_timePassed >= m_currentAnimation.lock()->frameSeconds)
            {
                m_timePassed -= m_currentAnimation.lock()->frameSeconds;
                
                m_currentFrame = m_currentAnimation.lock()->frames[m_currentAnimationIndex];
                ++m_currentAnimationIndex;
                
                if (m_currentAnimationIndex >= m_currentAnimation.lock()->frames.size())
                {
                    m_currentAnimationIndex = 0;
                }
            }
        }
    }
}
