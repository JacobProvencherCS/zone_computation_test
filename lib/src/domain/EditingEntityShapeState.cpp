#include "domain/EditingEntityShapeState.h"

#include "domain/IdleState.h"

namespace Collarobotion
{
    EditingEntityShapeState::EditingEntityShapeState(std::unique_ptr<IShapeEditor> p_shapeEdit) : m_shapeEdit(
        std::move(p_shapeEdit)
    ) {}

    std::unique_ptr<IInteractionState> EditingEntityShapeState::handle(const PointerState &p_pointer, Scene *p_scene)
    {
        if (!p_pointer.justPressed)
            return std::make_unique<IdleState>();

        if (p_pointer.isDown)
        {
            m_shapeEdit->grab(p_pointer.position);
            return nullptr;
        }

        return nullptr;
    }
}
