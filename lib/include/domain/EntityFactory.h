#ifndef ZONE_COMPUTATION_TEST_ENTITYFACTORY_H
#define ZONE_COMPUTATION_TEST_ENTITYFACTORY_H

#include <memory>

#include "domain/Entity.h"
#include "domain/EntityType.h"

namespace Collarobotion
{
    class EntityFactory
    {
    public:
        static std::unique_ptr<Entity> create(EntityType p_type, const Point &p_position);
    };
}


#endif //ZONE_COMPUTATION_TEST_ENTITYFACTORY_H
