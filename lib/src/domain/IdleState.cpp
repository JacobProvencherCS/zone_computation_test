#include "domain/IdleState.h"

#include "domain/MovingEntityState.h"
#include "domain/EditingEntityShapeState.h"

namespace Collarobotion
{
    std::unique_ptr<IInteractionState> IdleState::handle(const PointerState &p_pointer, Scene *p_scene)
    {
        if (!p_pointer.isDown)
            return nullptr;

        if (auto editor = p_scene->tryGrabShape(p_pointer.position))
            return std::make_unique<EditingEntityShapeState>(std::move(editor));

        if (auto entityId = p_scene->findEntityAt(p_pointer.entityId))
            return std::make_unique<MovingEntityState>(entityId, p_pointer.position);

        return nullptr;
    }
}
