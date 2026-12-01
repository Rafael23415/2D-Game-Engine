#include "Scene.h"

#include <stdexcept>
#include <SDL3/SDL_timer.h>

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
        
        m_renderer = std::make_unique<Renderer>(name, windowSize);
        m_inputManager = std::make_unique<InputManager>();
        m_textureManager = std::make_unique<TextureManager>();
        
        Debug::Log("Created scene");
    }
    
    void Scene::Start()
    {
        for (auto i = m_actors.begin(); i != m_actors.end(); ++i)
        {
            (*i)->Start();
        }
        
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
            ++m_framesPassed;
            
            m_renderer->ClearContext();

            for (auto it = m_actors.begin(); it != m_actors.end();)
            {
                (*it)->Update(deltaTime);
                if (m_framesPassed % 60 == 0)
                {
                    (*it)->FixedUpdate(deltaTime);
                }
                
                if ((*it)->IsWaitingDestroy())
                {
                    m_actors.erase(it);
                }
                else
                {
                    if ((*it)->HasTexture())
                    {
                        m_renderer->Render((*it)->GetTransform(), (*it)->GetTexture(), (*it)->HasAnimator() ? (*it)->GetAnimator()->GetSpriteSheetFrame() : 0);
                    }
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
