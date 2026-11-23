/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#ifndef ZONE_COMPUTATION_TEST_IINTERACTIONSTATE_H
#define ZONE_COMPUTATION_TEST_IINTERACTIONSTATE_H

#include "domain/Scene.h"
#include "view/PointerState.h"

namespace Collarobotion
{
    /**
     * @class IInteractionState
     * @brief Interface representant un etat (pour la state machine qui gère l'interaction avec PointerState)
     */
    class IInteractionState
    {
    public:
        virtual ~IInteractionState() = default;
        virtual std::unique_ptr<IInteractionState> handle(const PointerState &p_pointer, Scene *p_scene) = 0;
    };
}


#endif //ZONE_COMPUTATION_TEST_IINTERACTIONSTATE_H
