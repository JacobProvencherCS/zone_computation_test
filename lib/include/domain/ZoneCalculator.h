/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#ifndef ZONE_COMPUTATION_TEST_ZONECALCULATOR_H
#define ZONE_COMPUTATION_TEST_ZONECALCULATOR_H

#include <vector>

#include "domain/Human.h"
#include "domain/ZoneSecurite.h"

namespace Collarobotion
{
    /**
     * @struct ZoneSettingsPayload
     * @brief Une structure de donnee qui contient les donnees necessaires pour calculer le rayon utilisé pour
     * le calcul des zones de securite
     */
    struct ZoneSettingsPayload
    {
        float humanSpeed;
        float tempsArret;
        float portee;
        float facteurMultiplicatif;
    };

    /**
     * @class ZoneCalculator
     * @brief Computes security zones calculations.
     * @note This class is bond to evolve overtime. That is one reason I decided to extract it from <code>RobotSurRail</code>
     */
    class ZoneCalculator
    {
    public:
        ZoneCalculator();
        std::vector<ZoneSecurite> operator()(const RobotSurRail &p_robot,
                                             const std::vector<Human *> &p_humans,
                                             ZoneColor p_color) const;

    private:
        static float _computeRadius(const ZoneSettingsPayload &p_payload, ZoneColor p_color);
        static std::vector<std::pair<float, float> > _computeZoneIntervals(const RobotSurRail &p_robot,
                                                                           const std::vector<Human *> &p_humans,
                                                                           ZoneColor p_color);
        static std::vector<ZoneSecurite> _convertPairToZoneSecurite(
            const std::vector<std::pair<float, float> > &p_intervals);
    };
}

#endif //ZONE_COMPUTATION_TEST_ZONECALCULATOR_H
