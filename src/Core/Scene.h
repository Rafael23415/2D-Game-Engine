#pragma once

#include <vector>
#include <memory>
#include <concepts>
#include <utility>

//#include "PhysicsWorld.h"
#include "Renderer.h"
#include "InputManager.h"
#include "TextureManager.h"
#include "Actor.h"
#include "Vector2DInt.h"

namespace Engineering2D
{
    /**
     * Scene where every entity in the game lives.
     */
    class Scene
    {
    public:
        Scene(const char* name, const Math::Vector2DInt& windowSize);
        ~Scene() = default;
        
        void Start();
        void Update();
        void ShutDown();

        template<typename T, typename... Args>
        requires std::derived_from<T, Actor>
        T& CreateActor(Args&&... args)
        {
            auto a = std::make_unique<T>(std::forward<Args>(args)...);
            T& ref = *a;
            m_actors.push_back(std::move(a));
            
            ref.Start();
            
            return ref;
        }
        
        template<typename T, typename... Args>
        requires std::derived_from<T, Actor>
        T& CreateActorWithTexture(const std::string& texturePath, const Math::Vector2DInt tiling, Args&&... args)
        {
            auto a = std::make_unique<T>(std::forward<Args>(args)...);
            T& ref = *a;
            m_actors.push_back(std::move(a));
            
            ref.SetTexture(CreateTexture(texturePath.c_str(), tiling));
            ref.Start();
            
            return ref;
        }
        
        std::shared_ptr<Texture> CreateTexture(const char* filePath, Math::Vector2DInt tilling) const;

        bool IsRunning() const;
        
    private:
        //std::unique_ptr<PhysicsWorld> m_physicsWorld;
        std::unique_ptr<Renderer> m_renderer;
        std::unique_ptr<InputManager> m_inputManager;
        std::unique_ptr<TextureManager> m_textureManager;
        
        std::vector<std::unique_ptr<Actor>> m_actors;
        
        float m_timePassed = 0;
        static constexpr float m_fixedTimeStep = 1.0f / 60.0f;
        static constexpr float m_maxFrameTime = 0.25f;
        bool m_isRunning = false;
    };
}
