#include "brickobject.h"
#include "../Scene/scene.h"

BrickObject::BrickObject(Scene* scene, QRect rect) : Gameobject(scene, rect) {
    type = Enum::E_ObjectType::E_Brick;
}

void BrickObject::initialize(){
}

void BrickObject::update(float deltaTime){
}

void BrickObject::collider(Gameobject* other, const QRect& preRect){
    destroy();
}

void BrickObject::render(QPainter &painter){
    painter.setBrush(Qt::red);
    Gameobject::render(painter);
}

void BrickObject::destroy(){
    scene->destroyBrick();
    Gameobject::destroy();
}
