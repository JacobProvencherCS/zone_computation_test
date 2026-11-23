/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#ifndef ZONE_COMPUTATION_TEST_MOVINGENTITYSTATE_H
#define ZONE_COMPUTATION_TEST_MOVINGENTITYSTATE_H

#include <memory>

#include "domain/IInteractionState.h"

namespace Collarobotion
{
    /**
     * @class MovingEntityState
     * @brief Etat où on est en train de deplacer la position globale d'un objet complexe du domaine
     */
    class MovingEntityState : public IInteractionState
    {
    public:
        MovingEntityState(Entity *p_entity, const Point &p_targetPos);
        std::unique_ptr<IInteractionState> handle(const PointerState &p_pointer, Scene *scene) override;

    private:
        Entity *m_entity;
        Point m_offset;
    };
}


#endif //ZONE_COMPUTATION_TEST_MOVINGENTITYSTATE_H
