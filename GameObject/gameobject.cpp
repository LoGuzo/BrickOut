#include "gameobject.h"

Gameobject::Gameobject()
    : state(E_State::E_Active)
    , velocity(QPointF(0,0))
    , color(Qt::white)
{
    type = Enum::E_ObjectType::E_None;
}

Gameobject::Gameobject(Scene* scene, QRect rect)
    : Gameobject()
{
    this->scene = scene;
    this->rect = rect;
}


Gameobject::~Gameobject(){
}

void Gameobject::initialize(){

}

void Gameobject::update(float deltaTime){
    QPointF deltaMove = velocity * deltaTime;
    rect.translate(deltaMove.toPoint());
}

void Gameobject::render(QPainter &painter){
    if(!isActive())
        return;
    painter.setBrush(color);
    painter.drawRect(getRect());
}

void Gameobject::destroy(){
    death();
}

void Gameobject::setActive(bool power){
    if(power) state = E_State::E_Active;
    if(power) state = E_State::E_Paused;
}
