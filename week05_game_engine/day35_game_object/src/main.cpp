#include <iostream>

#include "World.h"
#include "MovementComponent.h"
#include "HealthComponent.h"

#include "MovementSystem.h"

// void AddMovementComponent(MovementSystem &outMovementSystem, GameObject *outGameObject, const Vector2 &pos, const Vector2 &velocity)
// {
//     MovementComponent *movement = outGameObject->AddComponent<MovementComponent>(
//         pos,
//         velocity);

//     outMovementSystem.Register(movement);
// }

// void RemoveMovementComponent(MovementSystem &outMovementSystem, GameObject *outGameObject, const Vector2 &pos, const Vector2 &velocity)
// {
//     MovementComponent *movement = outGameObject->AddComponent<MovementComponent>(
//         pos,
//         velocity);

//     outMovementSystem.Register(movement);
// }

int main()
{
    MovementSystem movementSystem;
    World world;
    ObjectID playerID = world.CreateObject("Player");
    world.AddComponent<MovementComponent>(playerID,
                                          Vector2(0.f, 0.f),
                                          Vector2(0.7f, 0.2f));

    world.AddComponent<HealthComponent>(playerID,
                                        50,
                                        50);

    ObjectID monsterID = world.CreateObject("Monster");
    world.AddComponent<MovementComponent>(monsterID,
                                          Vector2(5.f, 5.f),
                                          Vector2(-0.7f, 0.2f));

    world.AddComponent<HealthComponent>(monsterID,
                                        50,
                                        50);

    world.PrintObjects();

    GameObject *player = world.FindObject(playerID);
    MovementComponent *playerMovement = nullptr;
    if (nullptr != player)
    {
        playerMovement = player->GetComponent<MovementComponent>();
    }

    if (nullptr != playerMovement)
    {
        std::cout << "owner name: " << playerMovement->GetOwner()->GetName() << '\n';
    }

    const float deltaTime = 1.f;
    for (int ii = 0; ii < 5; ++ii)
    {
        world.Update(deltaTime);
        // world.GetMovementSystem().Update(deltaTime);

        if (nullptr != playerMovement)
        {
            playerMovement->GetPosition().PrintVector("Player Position");
        }
    }

    world.RemoveComponent<MovementComponent>(player);

    if (MovementComponent *testMovement = player->GetComponent<MovementComponent>())
    {
        std::cout << "player has movement component.\n";
    }
    else
    {
        std::cout << "player has not movement component.\n";
    }

    world.RequestDestroyObject(playerID);
    world.Update(deltaTime);

    player = world.FindObject(playerID);
    if (nullptr == player)
    {
        std::cout << "player destroyed.\n";
    }

    world.PrintObjects();
    return 0;
}