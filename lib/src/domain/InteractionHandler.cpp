#include "domain/InteractionHandler.h"
#include "domain/IdleState.h"


namespace Collarobotion
{
    InteractionHandler::InteractionHandler(Scene *p_scene) : m_scenePtr(p_scene),
                                                             m_state(std::make_unique<IdleState>()) {}

    void InteractionHandler::update(const PointerState &p_pointerState)
    {
        if (auto nextState = m_state->handle(p_pointerState, m_scenePtr))
            m_state = std::move(nextState);
    }
}
