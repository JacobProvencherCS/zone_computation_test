/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#ifndef ZONE_COMPUTATION_TEST_IENTITYEDITORVISITOR_H
#define ZONE_COMPUTATION_TEST_IENTITYEDITORVISITOR_H

#include "Human.h"
#include "RobotSurRail.h"

namespace Collarobotion
{
    /**
     * @class IEntityEditorVisitor
     * @brief Interface pour toutes classes dites <i>Visitor</i>
     * @note Contrairement à <code>IEntityReadOnlyVisitor</code>, cette classe permet de faire des modifications des
     * objets complexes du domaine (e.g. Human, RobotSurRail, ZoneTravail, Piece, etc.)
     */
    class IEntityEditorVisitor
    {
    public:
        virtual ~IEntityEditorVisitor() = default;
        virtual void visit(Human &p_human) = 0;
        virtual void visit(RobotSurRail &p_robotSurRail) = 0;
    };
}

#endif //ZONE_COMPUTATION_TEST_IENTITYEDITORVISITOR_H
