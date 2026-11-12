#ifndef ZONE_COMPUTATION_TEST_IENTITYVISITOR_H
#define ZONE_COMPUTATION_TEST_IENTITYVISITOR_H


namespace Collarobotion
{
    class Human;
    class RobotSurRail;

    class IEntityVisitor
    {
    public:
        virtual ~IEntityVisitor() = default;
        virtual void visit(const Human &p_human) const = 0;
        virtual void visit(const RobotSurRail &p_robotSurRail) const = 0;
    };
}


#endif //ZONE_COMPUTATION_TEST_IENTITYVISITOR_H
