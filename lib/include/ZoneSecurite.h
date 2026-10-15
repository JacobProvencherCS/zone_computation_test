#ifndef ZONE_COMPUTATION_TEST_ZONESECURITY_H
#define ZONE_COMPUTATION_TEST_ZONESECURITY_H

#include "Scene.h"


namespace Collarobotion
{
    class ZoneSecurite
    {
    public:
        ZoneSecurite(const float &p_tLo, const float &p_tHi, const ZoneColor &p_color);
        ~ZoneSecurite();

        void draw(const RobotSurRail *p_robotSurRail) const;

    private:
        float m_tLo{};
        float m_tHi{};
        ZoneColor m_color{Green};
    };
}


#endif //ZONE_COMPUTATION_TEST_ZONESECURITY_H
