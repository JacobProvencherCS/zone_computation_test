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

    bool RobotSurRail::getResizingOrRotating() const
    {
        return m_isResizingOrRotating;
    }

    bool RobotSurRail::getMovingAll() const
    {
        return m_isMovingAll;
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

    void RobotSurRail::setResizingOrRotating(const bool p_isResizingOrRotating)
    {
        m_isResizingOrRotating = p_isResizingOrRotating;
    }

    void RobotSurRail::setMovingAll(const bool p_isMovingAll)
    {
        m_isMovingAll = p_isMovingAll;
    }

    void RobotSurRail::setGrabOffset(const Point &p_point)
    {
        m_grabOffset = p_point;
    }

    void RobotSurRail::setZones(const ZoneColor &p_color, const std::vector<std::pair<float, float> > &p_zones)
    {
        m_zones[p_color] = p_zones;
    }

    // TODO: have a ZoneCalculator outside of any class.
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

    // TODO: contains some `view` code... fix that
    void RobotSurRail::update(const PointerState &p_pointer)
    {
        const Point center = getPosition();
        const auto &[p1, p2] = getExtremityPositions();

        // (1) Grab: only on the press frame
        if (p_pointer.justPressed)
        {
            if (isCollision(p1 - p_pointer.position, k_grabRadius) ||
                isCollision(p2 - p_pointer.position, k_grabRadius))
            {
                setResizingOrRotating(true);
            } else if (isCollision(center - p_pointer.position, k_grabRadius))
            {
                setMovingAll(true);
                setGrabOffset(center - p_pointer.position);
            }
        }

        // (2) Release: robust even if the release frame is missed
        if (!p_pointer.isDown)
        {
            setResizingOrRotating(false);
            setMovingAll(false);
            return;
        }

        // (3) Move / resize
        if (getResizingOrRotating())
        {
            const Point delta = p_pointer.position - center;
            setLongueur(2 * std::hypot(delta.getX(), delta.getY()));
            setOrientation(std::atan2(delta.getY(), delta.getX()));
        } else if (getMovingAll())
        {
            setPosition(p_pointer.position + m_grabOffset);
        }
    }

    void RobotSurRail::updateSecurityZones(const std::vector<Human *> &p_humans)
    {
        for (const ZoneColor &color: {Yellow, Red})
            setZones(color, computeZoneIntervals(p_humans, color, true));
    }
}
