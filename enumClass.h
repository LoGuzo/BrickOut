#ifndef ENUMCLASS_H
#define ENUMCLASS_H

namespace Enum{
    enum class E_ComponentType{
        E_Collision,
        E_Input,
    };

    enum class E_CollisionType{
        E_Circle,
        E_Box,
        E_None
    };

    enum class E_ObjectType{
        E_Brick,
        E_Player,
        E_Ball,
        E_None
    };
}

#endif // ENUMCLASS_H
