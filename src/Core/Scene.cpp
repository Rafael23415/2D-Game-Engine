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
        
        Debug::Log("Created the scene");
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
            ++m_framesPassed;
            
            m_renderer->ClearContext();

            for (auto i = m_actors.begin(); i != m_actors.end();)
            {
                (*i)->Update(deltaTime);
                
                if (m_framesPassed % 60 == 0)
                {
                    (*i)->FixedUpdate(deltaTime);
                }
                
                if ((*i)->IsWaitingDestroy())
                {
                    m_actors.erase(i);
                }
                else
                {
                    if ((*i)->HasTexture())
                    {
                        m_renderer->Render((*i)->GetTransform(), (*i)->GetTexture(), (*i)->GetSpriteSheetFrame());
                    }
                    ++i;
                }
            }
            

            m_renderer->SwapWindow();
        }
    }

    void Scene::ShutDown()
    {
        m_isRunning = false;
    }

    std::shared_ptr<Texture> Scene::CreateTexture(const char* filePath, Vector2DInt tilling)
    {
        return m_textureManager.get()->GetTexture(filePath, tilling);
    }

    bool Scene::IsRunning() const
    {
        return m_isRunning;
    }
}
