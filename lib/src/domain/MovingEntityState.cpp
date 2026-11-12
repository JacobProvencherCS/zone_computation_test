#include "domain/MovingEntityState.h"

#include "domain/IdleState.h"

namespace Collarobotion
{
    MovingEntityState::MovingEntityState(Entity *p_entity, const Point &p_targetPos) : m_entity(p_entity),
        m_targetPos(p_targetPos) {}

    std::unique_ptr<IInteractionState> MovingEntityState::handle(const PointerState &p_pointer, Scene *scene)
    {
        if (!p_pointer.justPressed)
            return std::make_unique<IdleState>();

        if (p_pointer.isDown)
        {
            m_entity->setPosition(p_pointer.position + offsetFrom(m_targetPos));
            return nullptr;
        }

        return nullptr;
    }

    Point MovingEntityState::offsetFrom(const Point &p_target) const
    {
        return m_entity->getPosition() - p_target;
    }
}
