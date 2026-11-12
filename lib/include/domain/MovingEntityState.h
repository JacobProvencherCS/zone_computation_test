#ifndef ZONE_COMPUTATION_TEST_MOVINGENTITYSTATE_H
#define ZONE_COMPUTATION_TEST_MOVINGENTITYSTATE_H

#include <memory>

#include "domain/IInteractionState.h"

namespace Collarobotion
{
    class MovingEntityState : public IInteractionState
    {
    public:
        MovingEntityState(Entity *p_entity, const Point &p_targetPos);
        std::unique_ptr<IInteractionState> handle(const PointerState &p_pointer, Scene *scene) override;

    private:
        [[nodiscard]] Point offsetFrom(const Point &p_target) const;

        Entity *m_entity;
        Point m_targetPos;
    };
}


#endif //ZONE_COMPUTATION_TEST_MOVINGENTITYSTATE_H
