#ifndef ZONE_COMPUTATION_TEST_IENTITYVISITOR_H
#define ZONE_COMPUTATION_TEST_IENTITYVISITOR_H


namespace Collarobotion
{
    class Human;
    class RobotSurRail;

    /**
     * @class IEntityVisitor
     * @brief classe visiteur de Entity afin de pouvoir extraire des operations metiers hors des classes d'objets complexes
     */
    class IEntityVisitor
    {
    public:
        virtual ~IEntityVisitor() = default;
        virtual void visit(const Human &p_human) const = 0;               // will become `const IHumanReadOnly&` someday
        virtual void visit(const RobotSurRail &p_robotSurRail) const = 0; // become `const IRobotSurRailReadOnly&` someday
    };
}


#endif //ZONE_COMPUTATION_TEST_IENTITYVISITOR_H
