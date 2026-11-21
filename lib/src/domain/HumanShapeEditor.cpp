#include "domain/HumanShapeEditor.h"

#include <cmath>

#include "domain/Utils.h"

namespace Collarobotion
{
    HumanShapeEditor::HumanShapeEditor(Human &p_human) : m_human(p_human) {}

    bool HumanShapeEditor::tryGrabShape(const Point &p_pointer)
    {
        const Point delta = p_pointer - m_human.getPosition();
        const float dist = std::hypot(delta.getX(), delta.getY());
        return std::abs(dist - static_cast<float>(k_dotRadius)) <= k_grabRadius;
    }

    void HumanShapeEditor::grab(const Point &p_pointer)
    {
        // not implemented
    }
}
