#ifndef ZONE_COMPUTATION_TEST_ENTITYFACTORY_H
#define ZONE_COMPUTATION_TEST_ENTITYFACTORY_H

#include <memory>

#include "domain/Entity.h"
#include "domain/EntityType.h"

namespace Collarobotion
{
    // Classe implementant le Factory Design Pattern.
    // Elle s'occupe d'effectuer la creation d'objet selon le type donné en argument
    // Sera notamment utilisé par la methode Controller::addEntityAt(Point, std::uint32_t, EntityType)
    // Avoir une Factory permet d'eviter trop de couplage pour la methode addEntityAt
    // addEntityAt = addHumanAt + addRobotSurRailAt + addZoneTravailAt + addPieceRectangulaireAt + addPieceIrreguliereAt
    class EntityFactory
    {
    public:
        static std::unique_ptr<Entity> create(EntityType p_type, const Point &p_position);
    };
}


#endif //ZONE_COMPUTATION_TEST_ENTITYFACTORY_H
