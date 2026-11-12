#include "domain/Human.h"
#include "domain/RobotSurRail.h"

#include "domain/EntityFactory.h"

namespace Collarobotion
{
    std::unique_ptr<Entity> EntityFactory::create(const EntityType p_type, const Point &p_position)
    {
        switch (p_type)
        {
            case EntityType::Human: return std::make_unique<Human>(p_position);
            case EntityType::RobotSurRail: return std::make_unique<RobotSurRail>(p_position);
            default: ;
        }
        return nullptr;
    }
}
