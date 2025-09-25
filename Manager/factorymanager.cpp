#include "factorymanager.h"
#include "../GameObject/gameobject.h"
#include "../GameObject/ballobject.h"
#include "../GameObject/brickobject.h"
#include "../GameObject/playerobject.h"

Gameobject* FactoryManager::objectFactory(Scene* scene, Enum::E_ObjectType type, QRect rect){
    Gameobject* newObject = nullptr;
    switch (type) {
    case Enum::E_ObjectType::E_Ball:
        newObject = new BallObject(scene, rect);
        break;
    case Enum::E_ObjectType::E_Brick:
        newObject = new BrickObject(scene, rect);
        break;
    case Enum::E_ObjectType::E_Player:
        newObject = new PlayerObject(scene, rect);
        break;
    default:
        break;
    }

    return newObject;
}
