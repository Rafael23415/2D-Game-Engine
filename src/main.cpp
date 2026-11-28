#include "Debug.h"
#include "Scene.h"
#include "TestActor.h"
#include "Transform.h"
#include "Vector2D.h"

#include <exception>

using namespace Engineering2D;
using namespace Math;

int main(int argc, char* argv[])
{
    try
    {
        Scene scene{ "Test Game", {960, 720}, {5, 5} };
        
        auto& player = scene.CreateActor<TestActor>("Player", Transform{{1.0f,  0.0f}, 0.0f, Vector2D::one()});
        // auto& enemy1 = scene.CreateActor<TestActor>("Loner1", Transform{{ 0.5f,  0.5f}, 45.0f,Vector2D::one()});
        // auto& enemy2 = scene.CreateActor<TestActor>("Rusher", Transform{{-0.5f, -0.5f}, 0.0f, Vector2D::one()});
        // auto& enemy3 = scene.CreateActor<TestActor>("Loner2", Transform{{ 0.5f, -0.5f}, 90.0f, Vector2D::one()});
        // auto& enemy4 = scene.CreateActor<TestActor>("Loner2");
        
        player.SetTexture(scene.CreateTexture({ "assets/bbLogo.bmp" }));
        // enemy1.SetTexture(scene.CreateTexture({ "assets/LonerA.bmp" }));
        // enemy2.SetTexture(scene.CreateTexture({ "assets/LonerB.bmp" }));
        // enemy3.SetTexture(scene.CreateTexture({ "assets/LonerA.bmp" }));
        // enemy4.SetTexture(scene.CreateTexture({ "assets/LonerA.bmp" }));
        
        scene.Start();
    }
    catch(const std::exception& e)
    {
        Debug::LogError(e.what());
        return 1;
    }

    return 0;
}
