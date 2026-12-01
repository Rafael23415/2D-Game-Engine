#include "Transform.h"

#include <ostream>

namespace Engineering2D::Math
{
    std::ostream& operator<<(std::ostream& os, const Transform& t)
    {
        return os << "Position: " << t.position << " | Rotation: " << t.rotation << " | Scale: " << t.scale;
    }
}
