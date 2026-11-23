/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#ifndef ZONE_COMPUTATION_TEST_ENTITYFACTORY_H
#define ZONE_COMPUTATION_TEST_ENTITYFACTORY_H

#include <memory>

#include "domain/Entity.h"
#include "domain/EntityType.h"

namespace Collarobotion
{
    /**
     * @class EntityFactory
     * @brief Class that has the only responsibility of instantiating the right class objet.
     * @note Especially useful in <code>Controller::addEntityAt</code>
     * @note Having a factory class allows for less coupling
     */
    class EntityFactory
    {
    public:
        static std::unique_ptr<Entity> create(EntityType p_type, const Point &p_position);
    };
}


#endif //ZONE_COMPUTATION_TEST_ENTITYFACTORY_H
