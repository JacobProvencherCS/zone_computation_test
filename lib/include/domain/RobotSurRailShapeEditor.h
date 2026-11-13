#ifndef ZONE_COMPUTATION_TEST_ROBOTSURRAILSHAPEEDITOR_H
#define ZONE_COMPUTATION_TEST_ROBOTSURRAILSHAPEEDITOR_H

#include "domain/IShapeEditor.h"
#include "domain/RobotSurRail.h"

namespace Collarobotion
{
    // Classe qui contient toute logique de mise à jour des attributs d'un RobotSurRail en fonction de PointerState
    // Cela permet de garder les classes des objets du domaine exempt de toute autre responsabilite qui ne relevent pas de leur rôle.
    // C'est-a-dire: une classe representant un objet complexe du domaine ne devrait justement qu'etre ca, un objet complexe du domaine.
    // Et les "regles" de modifications de celle-ci ne la regarde pas.
    class RobotSurRailShapeEditor : public IShapeEditor
    {
    public:
        explicit RobotSurRailShapeEditor(RobotSurRail &p_robot);
        bool tryGrabShape(const Point &p_pointer) override;
        void grab(const Point &p_pointer) override;

    private:
        RobotSurRail &m_robot;
    };
}


#endif //ZONE_COMPUTATION_TEST_ROBOTSURRAILSHAPEEDITOR_H
