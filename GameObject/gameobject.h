#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

#include "../Header.h"
#include <QRect>
#include <QPainter>
#include <QWidget>

class Component;
class Scene;
class Gameobject
{
public:
    enum class E_State{
        E_Active,
        E_Paused,
        E_Dead,
        E_End
    };

    Gameobject();
    Gameobject(Scene* scene, QRect rect);
    virtual ~Gameobject();

public:
    virtual void                initialize();
    virtual void                update(float deltaTime);
    virtual void                collider(Gameobject* other, const QRect& preRect){};
    virtual void                render(QPainter &painter);

    virtual void                destroy();

public:
    void                        setActive(bool power);
    bool                        isActive() const {return state == E_State::E_Active;}

    void                        death() {state = E_State::E_Dead;}
    bool                        isDead() const {return state == E_State::E_Dead;}

    void                        setRect(const QRect& rect) {this->rect = rect;}
    QRect                       &getRect() {return rect;}

    E_State                     getState() const {return state;}
    Enum::E_ObjectType          getType() const {return type;}

    void                        setVelocity(const QPointF velocity) {this->velocity = velocity;}
    QPointF                     getVelocity() const{return velocity;}

    void                        setColor(const QBrush& color) {this->color = color;}
protected:
    Enum::E_ObjectType          type;
    QRect                       rect;
    QPointF                     velocity;
    Scene                       *scene;
    QBrush                      color;

private:
    E_State                     state;
};

#endif // GAMEOBJECT_H
