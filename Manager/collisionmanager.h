#ifndef COLLISIONMANAGER_H
#define COLLISIONMANAGER_H
#include "../Header.h"
class Gameobject;
class Scene;

class CollisionManager
{
public:
    void         update();

    void         chkCollision(Scene* scene);
    void         colliderCollision(Gameobject* left, Gameobject* right);

    void         setScene(Scene* _scene) { scene = _scene;}

private:
    Scene        *scene = nullptr;
};

#endif // COLLISIONMANAGER_H
