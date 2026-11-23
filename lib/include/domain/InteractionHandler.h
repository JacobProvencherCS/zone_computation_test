/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#ifndef ZONE_COMPUTATION_TEST_INTERACTIONHANDLER_H
#define ZONE_COMPUTATION_TEST_INTERACTIONHANDLER_H

#include <memory>

#include "domain/IInteractionState.h"
#include "view/PointerState.h"

namespace Collarobotion
{
    /**
     * @class InteractionHandler
     * @brief classe qui gere et orchestre la manipulation et les actions effetuctées sur la Scene
     */
    class InteractionHandler
    {
    public:
        explicit InteractionHandler(Scene *p_scene);
        virtual ~InteractionHandler() = default;
        virtual void update(const PointerState &p_pointerState);

    private:
        Scene *m_scenePtr;
        std::unique_ptr<IInteractionState> m_state;
    };
}


#endif //ZONE_COMPUTATION_TEST_INTERACTIONHANDLER_H
