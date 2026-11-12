#ifndef ZONE_COMPUTATION_TEST_SHAPEEDITORVISITOR_H
#define ZONE_COMPUTATION_TEST_SHAPEEDITORVISITOR_H

#include "domain/IShapeEditor.h"
#include "domain/IEntityVisitor.h"
#include "domain/Point.h"

namespace Collarobotion
{
    class ShapeEditorVisitor : public IEntityVisitor
    {
    public:
        explicit ShapeEditorVisitor(const Point &p_pointer);
        void visit(const Human &p_human) const override;
        void visit(const RobotSurRail &p_robotSurRail) const override;
        std::unique_ptr<IShapeEditor> getResult();

    private:
        Point m_pointer;
        std::unique_ptr<IShapeEditor> m_result;
    };
}


#endif //ZONE_COMPUTATION_TEST_SHAPEEDITORVISITOR_H
