/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#ifndef ZONE_COMPUTATION_TEST_IENTITYREADONLYVISITOR_H
#define ZONE_COMPUTATION_TEST_IENTITYREADONLYVISITOR_H


namespace Collarobotion
{
    class IHumanReadOnly;
    class IRobotSurRailReadOnly;
    /**
     * @class IEntityReadOnlyVisitor
     * @brief Classe visiteur de Entity afin de pouvoir extraire des operations metiers hors des classes d'objets complexes
     */
    class IEntityReadOnlyVisitor
    {
    public:
        virtual ~IEntityReadOnlyVisitor() = default;
        virtual void visit(const IHumanReadOnly &p_human) const = 0;
        virtual void visit(const IRobotSurRailReadOnly &p_robotSurRail) const = 0;
    };
}


#endif //ZONE_COMPUTATION_TEST_IENTITYVISITOR_H
