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
        Scene scene{ "Test Game", {2500, 1750}};
        
        auto& player = scene.CreateActor<TestActor>("Player", Transform{{-1000.0f,  0.0f}, 0.0f, Vector2D::one()});
        auto& enemy1 = scene.CreateActor<TestActor>("Loner1", Transform{{ 700.0f,  600.0f}, 45.0f,Vector2D::one()});
        auto& enemy2 = scene.CreateActor<TestActor>("Rusher", Transform{{0.0f, 100.0f}, 0.0f, Vector2D::one()});
        auto& enemy3 = scene.CreateActor<TestActor>("Loner2", Vector2D{ -800.0f, -200.0f }, 0.0f, Vector2D::one());
        auto& enemy4 = scene.CreateActor<TestActor>("Loner2");

        auto shipTexture = scene.CreateTexture("assets/Ship1.bmp", { 7, 1 });
        auto lonerATexture = scene.CreateTexture("assets/LonerA.bmp", { 4, 4 });
        auto rusherTexture = scene.CreateTexture("assets/rusher.bmp", { 4, 6 });

        player.SetTexture(shipTexture);
        enemy1.SetTexture(lonerATexture);
        enemy2.SetTexture(lonerATexture);
        enemy3.SetTexture(rusherTexture);
        enemy4.SetTexture(lonerATexture);
        
        scene.Start();
    }
    catch(const std::exception& e)
    {
        Debug::LogError(e.what());
        return 1;
    }

    return 0;
}
