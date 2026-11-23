/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#ifndef ZONE_COMPUTATION_TEST_EDITINGENTITYSHAPESTATE_H
#define ZONE_COMPUTATION_TEST_EDITINGENTITYSHAPESTATE_H

#include "domain/IInteractionState.h"

namespace Collarobotion
{
    /**
     * @class EditingEntityShapeState
     * @brief Class representing an InteractionState where we are modifying an entity's shape
     */
    class EditingEntityShapeState : public virtual IInteractionState
    {
    public:
        explicit EditingEntityShapeState(std::unique_ptr<IShapeEditor> p_shapeEdit);
        std::unique_ptr<IInteractionState> handle(const PointerState &p_pointer, Scene *p_scene) override;

    private:
        std::unique_ptr<IShapeEditor> m_shapeEdit;
    };
}


#endif //ZONE_COMPUTATION_TEST_EDITINGENTITYSHAPESTATE_H
