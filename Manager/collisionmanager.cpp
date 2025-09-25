#include "collisionmanager.h"
#include "../GameObject/gameobject.h"
#include "../GameObject/ballobject.h"
#include "../Scene/scene.h"

void CollisionManager::update(){
    if(scene)
        chkCollision(scene);
}

void CollisionManager::chkCollision(Scene* scene){
    BallObject* ball = scene->getBallobject();
    const std::vector<Gameobject*> Gameobjects = scene->getGameobjects();

    if(!ball->isActive())
        return;

    for(Gameobject* right : Gameobjects){
        if(!right->isActive())
            continue;

        if(ball == right)
            continue;

        colliderCollision(ball, right);
    }
}

void CollisionManager::colliderCollision(Gameobject* left, Gameobject* right){
    QRect leftRect = left->getRect();
    QRect rightRect = right->getRect();

    if(leftRect.intersects(rightRect)){
        left->collider(right, leftRect);
        right->collider(left, leftRect);
    }
}
