#ifndef ZONE_COMPUTATION_TEST_ENTITYDRAWERVISITOR_H
#define ZONE_COMPUTATION_TEST_ENTITYDRAWERVISITOR_H


#include "domain/IEntityReadOnlyVisitor.h"

namespace Collarobotion
{
    class EntityDrawerVisitor : public IEntityReadOnlyVisitor
    {
    public:
        void visit(const IHumanReadOnly &p_human) const override;
        void visit(const IRobotSurRailReadOnly &p_robotSurRail) const override;

    private:
        static void drawZones(const IRobotSurRailReadOnly &p_robotSurRail);
    };
}


#endif //ZONE_COMPUTATION_TEST_ENTITYDRAWERVISITOR_H
