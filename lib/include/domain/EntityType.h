#ifndef ZONE_COMPUTATION_TEST_ENTITYTYPE_H
#define ZONE_COMPUTATION_TEST_ENTITYTYPE_H

namespace Collarobotion
{
    // Declaration de tous les types d'objets contenu dans un scene.
    // Il s'agit des "feuilles" de l'arbre hiérarchique.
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
