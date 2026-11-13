#ifndef ZONE_COMPUTATION_TEST_HUMANSHAPEEDITOR_H
#define ZONE_COMPUTATION_TEST_HUMANSHAPEEDITOR_H

#include "domain/IShapeEditor.h"
#include "Human.h"

namespace Collarobotion
{
    // Classe qui permet d'extraire le logique de mise à jour des attributs d'un Human en fonction de PointerState
    // Cela permet de garder les classes des objets du domaine exempt de toute autre responsabilite qui ne relevent pas de leur rôle
    // C'est-a-dire: une classe representant un objet complexe du domaine ne devrait justement qu'etre ca, un objet. Mais les "regles"
    // de modifications de celle-ci ne la regarde pas.
    class HumanShapeEditor : public IShapeEditor
    {
    public:
        explicit HumanShapeEditor(Human &p_human);
        bool tryGrabShape(const Point &p_pointer) override;
        void grab(const Point &p_pointer) override;

    private:
        Human &m_human;
    };
}


#endif //ZONE_COMPUTATION_TEST_HUMANSHAPEEDITOR_H
