#include "domain/MovingEntityState.h"

#include "domain/IdleState.h"

namespace Collarobotion
{
    MovingEntityState::MovingEntityState(Entity *p_entity, const Point &p_targetPos) : m_entity(p_entity),
        m_offset(p_entity->getPosition() - p_targetPos) {}

    std::unique_ptr<IInteractionState> MovingEntityState::handle(const PointerState &p_pointer, Scene *scene)
    {
        if (!p_pointer.isDown)
            return std::make_unique<IdleState>();

        m_entity->setPosition(p_pointer.position + m_offset);
        return nullptr;
    }
    
    // TODO: remove this method...
    Point MovingEntityState::offsetFrom(const Point &p_target) const
    {
        return m_entity->getPosition() - p_target;
    }
}
