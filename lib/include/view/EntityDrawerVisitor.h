#ifndef ZONE_COMPUTATION_TEST_ENTITYDRAWERVISITOR_H
#define ZONE_COMPUTATION_TEST_ENTITYDRAWERVISITOR_H


#include "domain/IEntityVisitor.h"

namespace Collarobotion
{
    class EntityDrawerVisitor : public IEntityVisitor
    {
    public:
        void visit(const Human &p_human) const override;
        void visit(const RobotSurRail &p_robotSurRail) const override;
    };
}


#endif //ZONE_COMPUTATION_TEST_ENTITYDRAWERVISITOR_H
