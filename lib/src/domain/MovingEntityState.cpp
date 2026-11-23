/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#include "domain/MovingEntityState.h"

#include "domain/IdleState.h"

namespace Collarobotion
{
    /**
     * @brief Une description trop cool.
     * @param p_entity
     * @param p_targetPos
     */
    MovingEntityState::MovingEntityState(Entity *p_entity, const Point &p_targetPos) : m_entity(p_entity),
        m_offset(p_entity->getPosition() - p_targetPos) {}

    /**
     * @brief Une description trop cool.
     * @param p_pointer
     * @param scene
     * @return
     */
    std::unique_ptr<IInteractionState> MovingEntityState::handle(const PointerState &p_pointer, Scene *scene)
    {
        if (!p_pointer.isDown)
            return std::make_unique<IdleState>();

        m_entity->setPosition(p_pointer.position + m_offset);
        return nullptr;
    }
}
