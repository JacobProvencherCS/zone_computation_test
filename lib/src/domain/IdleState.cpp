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

        if (auto entityPtr = p_scene->selectEntityAt(p_pointer.position))
            return std::make_unique<MovingEntityState>(entityPtr, p_pointer.position);

        return nullptr;
    }
}
