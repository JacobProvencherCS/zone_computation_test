#include "domain/IdleState.h"
#include "domain/MovingEntityState.h"
#include "domain/EditingEntityShapeState.h"

namespace Collarobotion
{
    std::unique_ptr<IInteractionState> IdleState::handle(const PointerState &p_pointer, Scene *p_scene)
    {
        // Stay in current state (a.k.a. IdleState)
        if (!p_pointer.isDown)
            return nullptr;

        // Move to EditingEntityShapeState
        if (auto editor = p_scene->tryGrabShape(p_pointer.position))
            return std::make_unique<EditingEntityShapeState>(std::move(editor));

        // Movie to MovingEntityState
        if (auto entityPtr = p_scene->selectEntityAt(p_pointer.position))
            return std::make_unique<MovingEntityState>(entityPtr, p_pointer.position);

        return nullptr;
    }
}
