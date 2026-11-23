/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#ifndef ZONE_COMPUTATION_TEST_CONTROLLER_H
#define ZONE_COMPUTATION_TEST_CONTROLLER_H


#include "domain/Point.h"
#include "domain/EntityType.h"
#include "view/PointerState.h"
#include "domain/InteractionHandler.h"

namespace Collarobotion
{
    /**
     * @class Controller
     * @brief Class that has the responsibility to be the interface between the view layer and domain layer.
     */
    class Controller
    {
    public:
        explicit Controller(Scene *p_scene);
        ~Controller();

        void updateScene(const PointerState &p_pointer);

        void addEntityAt(const Point &p_position, std::uint32_t p_entityId, EntityType p_type) const;
        void removeEntity(std::uint32_t p_entityId) const;
        void selectEntity(std::uint32_t p_entityId) const;
        void moveEntity(std::uint32_t p_entityId, const Point &p_to) const;
        void editEntity(std::uint32_t p_entityId, const Point &p_to) const;

    private:
        Scene *m_scene;
        InteractionHandler m_interactionHandler{m_scene};
    };
}


#endif //ZONE_COMPUTATION_TEST_CONTROLLER_H
