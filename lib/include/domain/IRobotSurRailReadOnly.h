#ifndef ZONE_COMPUTATION_TEST_IROBOTSURRAILREADONLY_H
#define ZONE_COMPUTATION_TEST_IROBOTSURRAILREADONLY_H


#include "ZoneColor.h"
#include "IEntityReadOnly.h"

namespace Collarobotion
{
    class IRobotSurRailReadOnly : public virtual IEntityReadOnly
    {
    public:
        [[nodiscard]] virtual std::pair<Point, Point> getExtremityPositions() const = 0;
        [[nodiscard]] virtual const std::vector<std::pair<float, float> > &getZones(const ZoneColor &p_color) const = 0;
    };
}

#endif //ZONE_COMPUTATION_TEST_IROBOTSURRAILREADONLY_H
