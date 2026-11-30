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
        
        m_graphics = std::make_unique<Graphics>(name, windowSize);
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
            
            m_graphics->ClearContext();

            for (auto i = m_actors.begin(); i != m_actors.end();)
            {
                (*i)->Update(deltaTime);
                
                if ((*i)->IsWaitingDestroy())
                {
                    m_actors.erase(i);
                }
                else
                {
                    if ((*i)->HasTexture())
                    {
                        m_graphics->Render((*i)->GetTransform(), (*i)->GetTexture());
                    }
                    ++i;
                }
            }
            

            m_graphics->SwapWindow();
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
