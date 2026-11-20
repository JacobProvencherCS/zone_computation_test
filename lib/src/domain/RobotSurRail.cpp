#include <cmath>

#include "domain/RobotSurRail.h"
#include "domain/IEntityReadOnlyVisitor.h"
#include "domain/IEntityEditorVisitor.h"
#include "domain/Scene.h"
#include "domain/Utils.h"

namespace Collarobotion
{
    RobotSurRail::RobotSurRail(const Point &p_pos,
                               const float p_longueur,
                               const float p_orientation,
                               const float p_portee,
                               const float p_tempsArret) : Entity(p_pos),
                                                           m_longueur(p_longueur),
                                                           m_orientation(p_orientation),
                                                           m_portee(p_portee),
                                                           m_tempsArret(p_tempsArret) {}

    float RobotSurRail::getLongueur() const
    {
        return m_longueur;
    }

    float RobotSurRail::getOrientation() const
    {
        return m_orientation;
    }

    float RobotSurRail::getPortee() const
    {
        return m_portee;
    }

    float RobotSurRail::getTempsArret() const
    {
        return m_tempsArret;
    }

    const std::vector<std::pair<float, float> > &RobotSurRail::getZones(const ZoneColor &p_color) const
    {
        return m_zones.at(p_color);
    }

    std::pair<Point, Point> RobotSurRail::getExtremityPositions() const
    {
        const float deltaX = m_longueur / 2.0f * std::cos(m_orientation);
        const float deltaY = m_longueur / 2.0f * std::sin(m_orientation);
        const Point center = getPosition();

        return {
            Point{center.getX() - deltaX, center.getY() - deltaY},
            Point{center.getX() + deltaX, center.getY() + deltaY},
        };
    }

    void RobotSurRail::setLongueur(const float p_longueur)
    {
        m_longueur = p_longueur;
    }

    void RobotSurRail::setOrientation(const float p_orientation)
    {
        m_orientation = p_orientation;
    }

    void RobotSurRail::setPortee(const float p_portee)
    {
        m_portee = p_portee;
    }

    void RobotSurRail::setTempsArret(const float p_tempsArret)
    {
        m_tempsArret = p_tempsArret;
    }

    void RobotSurRail::setZones(const ZoneColor &p_color, const std::vector<std::pair<float, float> > &p_zones)
    {
        m_zones[p_color] = p_zones;
    }

    // TODO: could do a ZoneEditorVisitor (child of IEntityEditorVisitor)?
    std::vector<std::pair<float, float> > RobotSurRail::computeZoneIntervals(const std::vector<Human *> &p_humans,
                                                                             ZoneColor p_color,
                                                                             bool p_inclurePortee) const
    {
        std::vector<std::pair<float, float> > intervals;
        for (const auto &human: p_humans)
        {
            const float radius{
                Human::getSpeed() * getTempsArret() * (p_color == Red ? 1.0f : k_facteurMultiplicatif)
                +
                getPortee() * static_cast<float>(p_inclurePortee)
            };
            if (const auto interval = getCircleSegmentInterval(getExtremityPositions(), {human->getPosition(), radius}))
                intervals.push_back(*interval);
        }

        return merge1dIntervals(intervals);
    }

    void RobotSurRail::accept(const IEntityReadOnlyVisitor &p_visitor) const
    {
        p_visitor.visit(*this);
    }

    void RobotSurRail::accept(IEntityEditorVisitor &p_visitor)
    {
        p_visitor.visit(*this);
    }

    void RobotSurRail::updateSecurityZones(const std::vector<Human *> &p_humans)
    {
        for (const ZoneColor &color: {Yellow, Red})
            setZones(color, computeZoneIntervals(p_humans, color, true));
    }
}
