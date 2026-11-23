/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#ifndef ZONE_COMPUTATION_TEST_ZONESECURITY_H
#define ZONE_COMPUTATION_TEST_ZONESECURITY_H

#include "ZoneColor.h"

namespace Collarobotion
{
    class RobotSurRail;

    /**
     * @class ZoneSecurite
     * @brief Une classe ZoneSecurite. C'est surtout l'équivalent d'un std::pair<float, float>
     */
    class ZoneSecurite
    {
    public:
        ZoneSecurite(const float &p_tLo, const float &p_tHi, const ZoneColor &p_color = Green);

        [[nodiscard]] float getTLo() const;
        [[nodiscard]] float getTHi() const;
        [[nodiscard]] ZoneColor getZoneColor() const;

        void setTLo(float p_tLo);
        void setTHi(float p_tHi);

    private:
        float m_tLo{};
        float m_tHi{};
        ZoneColor m_color{Green};
    };
}


#endif //ZONE_COMPUTATION_TEST_ZONESECURITY_H
