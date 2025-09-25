#ifndef BALLOBJECT_H
#define BALLOBJECT_H

#include "gameobject.h"

class BallObject : public Gameobject
{
public:
    BallObject(Scene* scene, QRect rect);

public:
    virtual void                initialize() override;
    virtual void                update(float deltaTime) override;
    virtual void                collider(Gameobject* other, const QRect& preRect) override;
    virtual void                render(QPainter &painter) override;

    virtual void                destroy() override;

public:
    void                        setFirestVelocity() {firstVelocity = velocity.y();}

private:
    void                        move();

private:
    float                       firstVelocity;
};

#endif // BALLOBJECT_H
