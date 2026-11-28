#pragma once

#include "Vector2D.h"

namespace Engineering2D::Math
{
    /**
     * 
     */
    struct Transform
    {
        Vector2D position { Vector2D::zero() };
        float rotation { 0.0f };
        Vector2D scale { Vector2D::one() };
    };
}
