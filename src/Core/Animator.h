#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "TextureManager.h"

namespace Engineering2D
{
    struct Animation
    {
        std::vector<int> frames;
        float frameSeconds;
        
        bool operator==(const Animation& anim) const;
        bool operator!=(const Animation& anim) const;
    };

    class Animator
    {
    public:
        Animator(const std::weak_ptr<Texture>& texture);
        ~Animator() = default;
        
        Animator(const Animator& anim) = delete;
        Animator& operator=(const Animator& anim) = delete;
        Animator(Animator&& anim) noexcept;
        Animator& operator=(Animator&& anim) noexcept;
        
        void CreateAnimation(const std::string& name, const std::vector<int>& animation, float speed);
        void PlayAnimation(const std::string& name);
        const int& GetSpriteSheetFrame() const;
        
        void Update(float deltaTime);

    private:
        std::weak_ptr<Texture> m_texture;
        
        float m_timePassed = 0;
        int m_currentFrame = 0;
        int m_currentAnimationIndex = 0;
        std::weak_ptr<Animation> m_currentAnimation;
        std::unordered_map<std::string, std::shared_ptr<Animation>> m_animations;
    };
}
