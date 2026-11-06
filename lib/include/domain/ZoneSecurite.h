#ifndef ZONE_COMPUTATION_TEST_ZONESECURITY_H
#define ZONE_COMPUTATION_TEST_ZONESECURITY_H

#include "ZoneColor.h"

namespace Collarobotion
{
    class RobotSurRail;

    class ZoneSecurite
    {
    public:
        ZoneSecurite(const float &p_tLo, const float &p_tHi, const ZoneColor &p_color = Green);
        ~ZoneSecurite();

        [[nodiscard]] float getTLo() const;
        [[nodiscard]] float getTHi() const;
        [[nodiscard]] ZoneColor getZoneColor() const;

        void setTLo(float p_tLo);
        void setTHi(float p_tHi);

        // TODO `view` method...
        void draw(const RobotSurRail *p_robotSurRail) const;

    private:
        float m_tLo{};
        float m_tHi{};
        ZoneColor m_color{Green};
    };
}


#endif //ZONE_COMPUTATION_TEST_ZONESECURITY_H
