/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#include "domain/EditingEntityShapeState.h"

#include "domain/IdleState.h"

namespace Collarobotion
{
    /**
     * @brief Une description trop cool.
     * @param p_shapeEdit
     */
    EditingEntityShapeState::EditingEntityShapeState(std::unique_ptr<IShapeEditor> p_shapeEdit) : m_shapeEdit(
        std::move(p_shapeEdit)
    ) {}

    /**
     * @brief Une description trop cool.
     * @param p_pointer
     * @param p_scene
     * @return
     */
    std::unique_ptr<IInteractionState> EditingEntityShapeState::handle(const PointerState &p_pointer, Scene *p_scene)
    {
        if (!p_pointer.isDown)
            return std::make_unique<IdleState>();

        m_shapeEdit->grab(p_pointer.position);
        return nullptr;
    }
}
