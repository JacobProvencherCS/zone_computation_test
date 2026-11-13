#ifndef ZONE_COMPUTATION_TEST_IINTERACTIONSTATE_H
#define ZONE_COMPUTATION_TEST_IINTERACTIONSTATE_H

#include "domain/Scene.h"
#include "view/PointerState.h"

namespace Collarobotion
{
    class IInteractionState
    {
    public:
        virtual ~IInteractionState() = default;
        virtual std::unique_ptr<IInteractionState> handle(const PointerState &p_pointer, Scene *p_scene) = 0;
    };
}


#endif //ZONE_COMPUTATION_TEST_IINTERACTIONSTATE_H
