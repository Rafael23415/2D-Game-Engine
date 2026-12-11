#include "Scene.h"

#include <SDL3/SDL_timer.h>
#include <stdexcept>
#include <algorithm>

#include "Debug.h"

namespace Engineering2D
{
    using namespace Math;

    Scene::Scene(const char* name, const Vector2DInt& windowSize)
    {
        if (windowSize.x <= 0 || windowSize.y <= 0)
        {
            throw std::invalid_argument{"The window size must be greater than zero."};
        }
        
        m_isRunning = true;

        m_renderer = std::make_unique<Renderer2D>(name, windowSize);
        m_physicsWorld = std::make_unique<PhysicsWorld>();
        m_inputManager = std::make_unique<InputManager>();
        m_textureManager = std::make_unique<TextureManager>();

        Debug::Log("Created scene");
    }
    
    void Scene::Start()
    {
        Update();
    }

    void Scene::Update()
    {
        static Uint64 prevTime;
        static Uint64 currentTime;
        static float deltaTime;
        
        while (m_isRunning)
        {
            m_inputManager->ProcessInput();
            
            if (m_inputManager->IsWaitingShutdown())
            {
                m_isRunning = false;
            }

            prevTime = currentTime;
            currentTime = SDL_GetTicksNS();
            deltaTime = (currentTime - prevTime) / 1e9f;
            m_timePassed += std::min(deltaTime, m_maxFrameTime);
            
            m_renderer->ClearContext();

            // Fixed Update
            while (m_timePassed >= m_fixedTimeStep)
            {
                m_physicsWorld->WorldFixedUpdate(m_fixedTimeStep);

                for (auto it = m_actors.begin(); it != m_actors.end(); ++it)
                {
                    (*it)->FixedUpdate(m_fixedTimeStep);
                    (*it)->InternalFixedUpdate(m_fixedTimeStep);
                }
                
                m_timePassed -= m_fixedTimeStep;
            }
            
            // Update
            for (auto it = m_actors.begin(); it != m_actors.end();)
            {
                (*it)->Update(deltaTime);
                (*it)->InternalAnimationUpdate(deltaTime);
                
                if ((*it)->HasTexture())
                {
                    m_renderer->Render((*it)->GetTransform(), (*it)->GetTexture(), (*it)->HasAnimator() ? (*it)->GetAnimator()->GetSpriteSheetFrame() : 0);
                }

                if ((*it)->IsWaitingDestroy())
                {
                    it = m_actors.erase(it);
                }
                else
                {
                    ++it;
                }
            }
            
            m_renderer->SwapWindow();
        }
    }

    void Scene::ShutDown()
    {
        m_isRunning = false;
    }

    std::shared_ptr<Texture> Scene::CreateTexture(const char* filePath, Vector2DInt tilling) const
    {
        return m_textureManager->GetTexture(filePath, tilling);
    }

    bool Scene::IsRunning() const
    {
        return m_isRunning;
    }
}
