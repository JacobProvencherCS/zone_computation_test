#include "domain/HumanShapeEditor.h"

#include <cmath>

#include "domain/Utils.h"

namespace Collarobotion
{
    bool HumanShapeEditor::tryGrabShape(const Point &p_pointer)
    {
        const Point delta = p_pointer - m_human.getPosition();
        const float dist = std::hypot(delta.getX(), delta.getY());
        return std::abs(dist - k_dotRadius) <= k_grabRadius;
    }

    void HumanShapeEditor::grab(const Point &p_pointer)
    {
        // not implemented
    }
}
