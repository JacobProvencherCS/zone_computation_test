/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#include "domain/InteractionHandler.h"
#include "domain/IdleState.h"


namespace Collarobotion
{
    /**
     * @brief Une description trop cool.
     * @param p_scene
     */
    InteractionHandler::InteractionHandler(Scene *p_scene) : m_scenePtr(p_scene),
                                                             m_state(std::make_unique<IdleState>()) {}

    /**
     * @brief
     * @param p_pointerState
     */
    void InteractionHandler::update(const PointerState &p_pointerState)
    {
        if (auto nextState = m_state->handle(p_pointerState, m_scenePtr))
            m_state = std::move(nextState);
    }
}
