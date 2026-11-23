/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#ifndef ZONE_COMPUTATION_TEST_IROBOTSURRAILREADONLY_H
#define ZONE_COMPUTATION_TEST_IROBOTSURRAILREADONLY_H


#include "ZoneColor.h"
#include "ZoneSecurite.h"
#include "IEntityReadOnly.h"

namespace Collarobotion
{
    /**
     * @class IRobotSurRailReadOnly
     * @todo Point should have a PointReadOnly version also...
     * @todo ZoneSecurite should have a ZoneSecuriteReadOnly version also...
     * @brief Une description trop cool.
     */
    class IRobotSurRailReadOnly : public virtual IEntityReadOnly
    {
    public:
        [[nodiscard]] virtual std::pair<Point, Point> getExtremityPositions() const = 0;
        [[nodiscard]] virtual const std::vector<ZoneSecurite> &getZones(const ZoneColor &p_color) const = 0;
    };
}

#endif //ZONE_COMPUTATION_TEST_IROBOTSURRAILREADONLY_H
