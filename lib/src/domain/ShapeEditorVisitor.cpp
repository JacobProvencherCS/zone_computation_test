#include <memory>
#include "domain/ShapeEditorVisitor.h"
#include "domain/RobotSurRailShapeEditor.h"


namespace Collarobotion
{
    ShapeEditorVisitor::ShapeEditorVisitor(const Point &p_pointer) : m_pointer(p_pointer) {}
    void ShapeEditorVisitor::visit(Human &p_human) {}

    void ShapeEditorVisitor::visit(RobotSurRail &p_robotSurRail)
    {
        if (auto editor = std::make_unique<RobotSurRailShapeEditor>(p_robotSurRail); editor->tryGrabShape(m_pointer))
            m_result = std::move(editor);
    }

    std::unique_ptr<IShapeEditor> ShapeEditorVisitor::getResult()
    {
        return std::move(m_result);
    }
}
