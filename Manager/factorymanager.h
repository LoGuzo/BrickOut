#ifndef FACTORYMANAGER_H
#define FACTORYMANAGER_H
#include "../Header.h"
#include <QRect>
#include <QWidget>

class Gameobject;
class Scene;

class FactoryManager
{
public:
    Gameobject         *objectFactory(Scene* scene, Enum::E_ObjectType type, QRect rect);
};

#endif // FACTORYMANAGER_H
