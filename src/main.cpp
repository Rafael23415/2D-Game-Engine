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
        Scene scene{ "Test Game", {960, 720}};
        
        scene.CreateActorWithTexture<TestActor>("assets/Ship1.bmp",  { 7, 1 },
                                                   "Player", Transform{{-300.0f,  100.0f}, 0.0f, Vector2D::one()});
        
        scene.CreateActorWithTexture<TestActor>("assets/LonerA.bmp", { 4, 4 },
                                                   "Loner1", Transform{{ 200.0f,  250.0f}, 45.0f,Vector2D::one()});
        
        scene.CreateActorWithTexture<TestActor>("assets/rusher.bmp", { 4, 6 },
                                                   "Rusher", Transform{{0.0f, 100.0f}, -135.0f, Vector2D::one()});
        
        scene.CreateActorWithTexture<TestActor>("assets/GAster96.bmp", { 5, 5 },
                                                   "Asteroid", Vector2D{ -150.0f, -200.0f }, 0.0f, Vector2D::one());
        
        scene.CreateActorWithTexture<TestActor>("assets/LonerA.bmp", { 4, 4 },
                                                   "Loner2");
        
        scene.Start();
    }
    catch(const std::exception& e)
    {
        Debug::LogError(e.what());
        return 1;
    }

    return 0;
}
