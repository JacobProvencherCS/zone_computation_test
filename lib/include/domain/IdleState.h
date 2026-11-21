#ifndef ZONE_COMPUTATION_TEST_IDLESTATE_H
#define ZONE_COMPUTATION_TEST_IDLESTATE_H

#include <memory>
#include "domain/IInteractionState.h"

namespace Collarobotion
{
    /**
     * @class IdleState
     * @brief Class that represents system's idle state
     */
    class IdleState : public IInteractionState
    {
    public:
        std::unique_ptr<IInteractionState> handle(const PointerState &p_pointer, Scene *p_scene) override;
    };
}


#endif //ZONE_COMPUTATION_TEST_IDLESTATE_H
