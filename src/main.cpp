#include "Debug.h"
#include "Scene.h"
#include "Transform.h"
#include "Vector2D.h"

#include "TestActor.h"
#include "Background.h"
#include "Floor.h"

#include <exception>

using namespace Engineering2D;
using namespace Math;

int main()
{
    try
    {
        Scene scene{ "Test Game", {960, 720}};
        
        auto& background = scene.CreateActor<Background>("Background", Transform{ .scale = Vector2D::one() * 2 });
        background.SetTexture(scene.CreateTexture("assets/galaxy2.bmp"));
        
        auto& floor = scene.CreateActor<Floor>("Floor", Transform{ .position = { 0.0f, -7.5f } });
        floor.SetTexture(scene.CreateTexture("assets/logo.bmp"));
        
        auto& player = scene.CreateActor<TestActor>("Player");
        player.SetTexture(scene.CreateTexture("assets/Ship1.bmp", { 7, 1 }));
        
        auto& loner = scene.CreateActor<TestActor>("Loner1", Transform{{ 200.0f, 25.0f}, 45.0f,Vector2D::one()});
        loner.SetTexture(scene.CreateTexture("assets/LonerA.bmp", { 4, 4 }));
        
        auto& rusher = scene.CreateActor<TestActor>("Rusher", Transform{{0.0f, 10.0f}, -135.0f, Vector2D::one()});
        rusher.SetTexture(scene.CreateTexture("assets/rusher.bmp", { 4, 6 }));
        
        auto& asteroid = scene.CreateActor<TestActor>("Asteroid", Vector2D{ -150.0f, -20.0f }, 0.0f, Vector2D::one());
        asteroid.SetTexture(scene.CreateTexture("assets/GAster96.bmp", { 5, 5 }));
        
        auto& loner2 = scene.CreateActor<TestActor>("Loner2");
        loner2.SetTexture(scene.CreateTexture("assets/LonerA.bmp", { 4, 4 }));
        
        scene.Start();
    }
    catch(const std::exception& e)
    {
        Debug::LogError(e.what());
        return 1;
    }

    return 0;
}
