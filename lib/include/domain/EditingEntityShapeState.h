#ifndef ZONE_COMPUTATION_TEST_EDITINGENTITYSHAPESTATE_H
#define ZONE_COMPUTATION_TEST_EDITINGENTITYSHAPESTATE_H

#include "domain/IInteractionState.h"

namespace Collarobotion
{
    // Etat où on est en train de modifier la forme d'un objet complexe du domaine
    // Returns to IdleState if mouse is not down anymore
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
