#include "domain/ZoneCalculator.h"

#include "domain/RobotSurRail.h"
#include "domain/Utils.h"

namespace Collarobotion
{
    ZoneCalculator::ZoneCalculator() = default;

    std::vector<ZoneSecurite> ZoneCalculator::operator()(const RobotSurRail &p_robot,
                                                         const std::vector<Human *> &p_humans,
                                                         const ZoneColor p_color) const
    {
        return _convertPairToZoneSecurite(_computeZoneIntervals(p_robot, p_humans, p_color));
    }

    float ZoneCalculator::_computeRadius(const ZoneSettingsPayload &p_payload, const ZoneColor p_color)
    {
        return p_payload.humanSpeed * p_payload.tempsArret * (p_color == Red
                                                                  ? 1.0f
                                                                  : p_payload.facteurMultiplicatif) + p_payload.portee;
    }

    std::vector<std::pair<float, float> > ZoneCalculator::_computeZoneIntervals(
        const RobotSurRail &p_robot, const std::vector<Human *> &p_humans, ZoneColor p_color
    )
    {
        std::vector<std::pair<float, float> > result;

        float radius = _computeRadius(
            {
                Human::getSpeed(),
                p_robot.getTempsArret(),
                p_robot.getPortee(),
                k_facteurMultiplicatif
            },
            p_color
        );

        for (const auto &human: p_humans)
            if (const auto interval = getCircleSegmentInterval(p_robot.getExtremityPositions(),
                                                               {human->getPosition(), radius}))
                result.push_back(*interval);

        return mergeIntervals(result);
    }

    std::vector<ZoneSecurite> ZoneCalculator::_convertPairToZoneSecurite(
        const std::vector<std::pair<float, float> > &p_intervals)
    {
        std::vector<ZoneSecurite> result;

        for (const auto &[tLo, tHi]: p_intervals)
            result.emplace_back(tLo, tHi);

        return result;
    }
}
