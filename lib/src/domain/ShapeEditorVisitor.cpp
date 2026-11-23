/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#include <memory>
#include "domain/ShapeEditorVisitor.h"
#include "domain/RobotSurRailShapeEditor.h"


namespace Collarobotion
{
    /**
     * @brief Une description trop cool.
     * @param p_pointer
     */
    ShapeEditorVisitor::ShapeEditorVisitor(const Point &p_pointer) : m_pointer(p_pointer) {}

    /**
     * @brief Une description trop cool.
     * @param p_human
     */
    void ShapeEditorVisitor::visit(Human &p_human) {}

    /**
     * @brief Une description trop cool.
     * @param p_robotSurRail
     */
    void ShapeEditorVisitor::visit(RobotSurRail &p_robotSurRail)
    {
        if (auto editor = std::make_unique<RobotSurRailShapeEditor>(p_robotSurRail); editor->tryGrabShape(m_pointer))
            m_result = std::move(editor);
    }

    /**
     * @brief Une description trop cool.
     * @return
     */
    std::unique_ptr<IShapeEditor> ShapeEditorVisitor::getResult()
    {
        return std::move(m_result);
    }
}
