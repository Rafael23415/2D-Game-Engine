#pragma once

#include "Vector2D.h"

#include <iosfwd>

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
    
    std::ostream& operator<<(std::ostream& os, const Transform& t);
}
