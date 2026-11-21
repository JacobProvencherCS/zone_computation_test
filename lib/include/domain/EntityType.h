#ifndef ZONE_COMPUTATION_TEST_ENTITYTYPE_H
#define ZONE_COMPUTATION_TEST_ENTITYTYPE_H

namespace Collarobotion
{
    /**
     * @enum EntityType
     * @brief Simple enum to declare domain object types
     * @note Useful for @c EntityFactory
     */
    enum class EntityType
    {
        Human,
        RobotSurRail,
        ZoneTravail,
        PieceRectangulaire,
        PieceIrreguliere
    };
}

#endif //ZONE_COMPUTATION_TEST_ENTITYTYPE_H
