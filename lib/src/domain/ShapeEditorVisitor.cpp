#include <memory>
#include "domain/ShapeEditorVisitor.h"
#include "domain/RobotSurRailShapeEditor.h"


namespace Collarobotion
{
    ShapeEditorVisitor::ShapeEditorVisitor(const Point &p_pointer) : m_pointer(p_pointer) {}
    void ShapeEditorVisitor::visit(const Human &p_human) const {}

    void ShapeEditorVisitor::visit(const RobotSurRail &p_robotSurRail) const
    {
        // TODO: const ISSUE
        if (auto editor = std::make_unique<RobotSurRailShapeEditor>(p_robotSurRail); editor->tryGrab(m_pointer))
            m_result = std::move(editor);
    }

    std::unique_ptr<IShapeEditor> ShapeEditorVisitor::getResult()
    {
        return std::move(m_result);
    }
}
