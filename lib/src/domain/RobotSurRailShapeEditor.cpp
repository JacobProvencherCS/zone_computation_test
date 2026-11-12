#include <cmath>

#include "domain/Utils.h"
#include "domain/RobotSurRailShapeEditor.h"

namespace Collarobotion
{
    RobotSurRailShapeEditor::RobotSurRailShapeEditor(RobotSurRail &p_robot) : m_robot(p_robot) {}

    bool RobotSurRailShapeEditor::tryGrabShape(const Point &p_pointer)
    {
        auto [a, b] = m_robot.getExtremityPositions();
        return isCollision(p_pointer - a, k_grabRadius) ||
               isCollision(p_pointer - b, k_grabRadius);
    }

    void RobotSurRailShapeEditor::grab(const Point &p_pointer)
    {
        const Point delta = p_pointer - m_robot.getPosition();
        m_robot.setLongueur(2 * std::hypot(delta.getX(), delta.getY()));
        m_robot.setOrientation(std::atan2(delta.getY(), delta.getX()));
    }
}
