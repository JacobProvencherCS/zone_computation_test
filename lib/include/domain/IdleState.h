#ifndef ZONE_COMPUTATION_TEST_IDLESTATE_H
#define ZONE_COMPUTATION_TEST_IDLESTATE_H

#include <memory>
#include "domain/IInteractionState.h"

namespace Collarobotion
{
    // Classe representant l'etat Idle du systeme.
    // C'est le moment où la souris n'est pas cliqué ou n'a pas précédemment cliqué sur l'ajout d'une nouvelle entité
    class IdleState : public IInteractionState
    {
    public:
        std::unique_ptr<IInteractionState> handle(const PointerState &p_pointer, Scene *p_scene) override;
    };
}


#endif //ZONE_COMPUTATION_TEST_IDLESTATE_H
