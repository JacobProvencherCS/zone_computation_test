/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#ifndef ZONE_COMPUTATION_TEST_ENTITYDRAWERVISITOR_H
#define ZONE_COMPUTATION_TEST_ENTITYDRAWERVISITOR_H


#include "domain/IEntityReadOnlyVisitor.h"

namespace Collarobotion
{
    /**
     * @class EntityDrawerVisitor
     * @brief Classe dans laquelle on fait l'implementation du code pour afficher les objets complexes du domaine
     * dans la fenetre d'affichage.
     */
    class EntityDrawerVisitor : public IEntityReadOnlyVisitor
    {
    public:
        void visit(const IHumanReadOnly &p_human) const override;
        void visit(const IRobotSurRailReadOnly &p_robotSurRail) const override;

    private:
        static void _drawZones(const IRobotSurRailReadOnly &p_robotSurRail);
    };
}


#endif //ZONE_COMPUTATION_TEST_ENTITYDRAWERVISITOR_H
