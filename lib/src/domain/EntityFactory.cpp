/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#include "domain/Human.h"
#include "domain/RobotSurRail.h"

#include "domain/EntityFactory.h"

namespace Collarobotion
{
    /**
     * @brief Une description trop cool.
     * @param p_type
     * @param p_position
     * @return
     */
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
