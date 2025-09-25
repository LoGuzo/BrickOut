#ifndef PLAYEROBJECT_H
#define PLAYEROBJECT_H

#include "gameobject.h"
#include <QKeyEvent>

class PlayerObject : public Gameobject
{
public:
    PlayerObject(Scene* scene, QRect rect);

public:
    virtual void                initialize() override;
    virtual void                update(float deltaTime) override;
    virtual void                render(QPainter &painter) override;

public:
    void                        pressKeyEvent(QKeyEvent *event);
    void                        releaseKeyEvent(QKeyEvent *event);

};

#endif // PLAYEROBJECT_H
