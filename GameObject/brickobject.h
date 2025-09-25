#ifndef BRICKOBJECT_H
#define BRICKOBJECT_H

#include "gameobject.h"

class BrickObject : public Gameobject
{
public:
    BrickObject(Scene* scene, QRect rect);

public:
    virtual void                initialize() override;
    virtual void                update(float deltaTime) override;
    virtual void                collider(Gameobject* other, const QRect& preRect) override;
    virtual void                render(QPainter &painter) override;

    virtual void                destroy() override;
};

#endif // BRICKOBJECT_H
