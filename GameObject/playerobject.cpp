#include "playerobject.h"
#include <QDebug>
#include "../Scene/scene.h"

PlayerObject::PlayerObject(Scene* scene, QRect rect) : Gameobject(scene, rect) {
    type = Enum::E_ObjectType::E_Player;
    color = Qt::cyan;
}

void PlayerObject::initialize(){
}

void PlayerObject::update(float deltaTime){
    Gameobject::update(deltaTime);
    // 좌우 벽 충돌 체크
    if (rect.left() < 0)
        rect.moveLeft(0);
    if (rect.right() > scene->width())
        rect.moveRight(scene->width());

    // 위아래 충돌
    if (rect.top() < 0)
        rect.moveTop(0);
    if (rect.bottom() > scene->height())
        rect.moveBottom(scene->height());
}

void PlayerObject::render(QPainter &painter){
    painter.setBrush(Qt::blue);
    Gameobject::render(painter);
}

void PlayerObject::pressKeyEvent(QKeyEvent *event){
    if (event->key() == Qt::Key_Left) {
        velocity.setX(-500);
    }

    if (event->key() == Qt::Key_Right) {
        velocity.setX(500);
    }
}

void PlayerObject::releaseKeyEvent(QKeyEvent *event){
    if (event->key() == Qt::Key_Left || event->key() == Qt::Key_Right) {
        velocity.setX(0);
    }
}
