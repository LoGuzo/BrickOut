#include "ballobject.h"
#include <QVector2D>
#include "../Scene/scene.h"
#include "../Manager/soundmanager.h"
#include "../Manager/singletonmanager.h"

BallObject::BallObject(Scene* scene, QRect rect) : Gameobject(scene, rect) {
    type = Enum::E_ObjectType::E_Ball;
    color = Qt::yellow;
}

void BallObject::initialize(){
    Gameobject::initialize();
    velocity = QPointF(0,200);
    firstVelocity = velocity.y();
}

void BallObject::update(float deltaTime){
    Gameobject::update(deltaTime);
    move();
}

void BallObject::collider(Gameobject* other, const QRect& preRect){
    const QRect& target = other->getRect();

    bool fromLeft = false;
    bool fromRight = false;
    bool fromTop = false;
    bool fromBottom = false;

    if(other->getType() != Enum::E_ObjectType::E_Player)
    {
        fromLeft   = preRect.right() <= target.left();
        fromRight  = preRect.left()  >= target.right();
        fromBottom = preRect.top()  >= target.bottom();
    }
    fromTop    = preRect.bottom() <= target.top();
    QVector2D vec(velocity);
    QVector2D norm = vec.normalized();
    QPointF delta = norm.toPointF();

    // 먼저 상하 판정
    if ((fromTop && delta.y() > 0) || (fromBottom && delta.y() < 0)) {
        velocity.setY(-velocity.y());

        if(fromTop)
            rect.moveBottom(target.top() - rect.height() - 1);
        else
            rect.moveTop(target.bottom() + rect.height() + 1);
    }
    // 아니면 좌우 판정
    else if ((fromLeft && delta.x() > 0) || (fromRight && delta.x() < 0)) {
        velocity.setX(-velocity.x());

        if (fromLeft)
            rect.moveLeft(target.left() - rect.width() - 1);
        else
            rect.moveRight(target.right() + 1);
    }
    // 엣지에 걸친 경우 대각 반사 (또는 랜덤하게 한쪽만)
    else {
        if (abs(delta.x()) > abs(delta.y()))
            velocity.setX(-velocity.x());
        else
            velocity.setY(-velocity.y());
    }
    if (abs(velocity.x()) < firstVelocity) {
        velocity.setX(velocity.x() < 0 ? -firstVelocity : firstVelocity);  // 최소 X속도 보장
    }

    SingletonManager<SoundManager>::instance().playSound(":/resources/ball.wav");
}

void BallObject::render(QPainter &painter){
    Gameobject::render(painter);
}

void BallObject::destroy(){
    scene->gameOver();
    Gameobject::destroy();
}

void BallObject::move(){
    // 좌, 우 벽 반사
    if (rect.left() <= 0) {
        velocity.setX(abs(velocity.x()));
        rect.moveLeft(rect.width() + 1);
        SingletonManager<SoundManager>::instance().playSound(":/resources/ball.wav");
    }
    else if (rect.right() >= scene->width()) {
        velocity.setX(-abs(velocity.x()));
        rect.moveRight(scene->width() - rect.width() - 1);
        // SingletonManager<SoundManager>::instance().playSound(":/resources/ball.wav", 1.f);
    }

    // 상단 벽 반사
    if (rect.top() <= 0) {
        velocity.setY(-velocity.y());
        rect.moveBottom(rect.height() - 1);
        SingletonManager<SoundManager>::instance().playSound(":/resources/ball.wav");
    }

    // 하단은 게임 오버
    if (rect.bottom() >= scene->height()) {
        // game over 처리
        destroy();
    }
}
