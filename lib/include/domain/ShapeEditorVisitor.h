#ifndef ZONE_COMPUTATION_TEST_SHAPEEDITORVISITOR_H
#define ZONE_COMPUTATION_TEST_SHAPEEDITORVISITOR_H

#include "domain/IShapeEditor.h"
#include "domain/IEntityEditorVisitor.h"
#include "domain/Point.h"

namespace Collarobotion
{
    // Une autre classe Visitor mais cette fois pour modifier la forme d'une entité
    // Le Visitor Design Pattern permet notamment d'extraire les opérations effectuées sur
    // des objets complexes du domaine afin de garder (autant que possible) le principe du
    // Single Responsibility: un objet, une responsabilité.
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
