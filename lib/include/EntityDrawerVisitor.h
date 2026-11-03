#ifndef ZONE_COMPUTATION_TEST_ENTITYDRAWERVISITOR_H
#define ZONE_COMPUTATION_TEST_ENTITYDRAWERVISITOR_H


#include "IEntityVisitor.h"

namespace Collarobotion
{
    class EntityDrawerVisitor : public IEntityVisitor
    {
    public:
        void visit(const Human &p_human) const override;
        void visit(const RobotSurRail &p_robotSurRail) const override;
    private:
        float m_grabRadius{1.0f};
        int m_dotRadius{6};
    };
}


#endif //ZONE_COMPUTATION_TEST_ENTITYDRAWERVISITOR_H
