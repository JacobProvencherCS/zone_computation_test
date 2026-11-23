/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#include "domain/HumanShapeEditor.h"

#include <cmath>

#include "domain/Utils.h"

namespace Collarobotion
{
    /**
     * @brief Une description trop cool.
     * @param p_human
     */
    HumanShapeEditor::HumanShapeEditor(Human &p_human) : m_human(p_human) {}

    /**
     * @brief Une description trop cool.
     * @param p_pointer
     * @return
     */
    bool HumanShapeEditor::tryGrabShape(const Point &p_pointer)
    {
        const Point delta = p_pointer - m_human.getPosition();
        const float dist = std::hypot(delta.getX(), delta.getY());
        return std::abs(dist - static_cast<float>(k_dotRadius)) <= k_grabRadius;
    }

    /**
     * @brief Une description trop cool.
     * @param p_pointer
     */
    void HumanShapeEditor::grab(const Point &p_pointer)
    {
        // not implemented
    }
}
