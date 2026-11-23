/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#ifndef ZONE_COMPUTATION_TEST_SHAPEEDITORVISITOR_H
#define ZONE_COMPUTATION_TEST_SHAPEEDITORVISITOR_H

#include "domain/IShapeEditor.h"
#include "domain/IEntityEditorVisitor.h"
#include "domain/Point.h"

namespace Collarobotion
{
    /**
     * @class ShapeEditorVisitor
     * @brief Une autre classe Visitor mais cette fois pour modifier la forme d'une entité
     */
    class ShapeEditorVisitor : public virtual IEntityEditorVisitor
    {
    public:
        explicit ShapeEditorVisitor(const Point &p_pointer);
        void visit(Human &p_human) override;
        void visit(RobotSurRail &p_robotSurRail) override;
        std::unique_ptr<IShapeEditor> getResult();

    private:
        Point m_pointer;
        std::unique_ptr<IShapeEditor> m_result;
    };
}


#endif //ZONE_COMPUTATION_TEST_SHAPEEDITORVISITOR_H
