#include <cmath>
#include "RobotSurRail.h"
#include "Scene.h"
#include "Utils.h"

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

    const float &RobotSurRail::getLongueur() const
    {
        return m_longueur;
    }

    const float &RobotSurRail::getOrientation() const
    {
        return m_orientation;
    }

    const float &RobotSurRail::getPortee() const
    {
        return m_portee;
    }

    const float &RobotSurRail::getTempsArret() const
    {
        return m_tempsArret;
    }

    const bool &RobotSurRail::getResizingOrRotating() const
    {
        return m_isResizingOrRotating;
    }

    const bool &RobotSurRail::getMovingAll() const
    {
        return m_isMovingAll;
    }

    const Color &RobotSurRail::getColor() const
    {
        return m_color;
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

    void RobotSurRail::setGrabOffset(float p_x, float p_y)
    {
        m_grabOffset.x = p_x;
        m_grabOffset.y = p_y;
    }

    void RobotSurRail::setZones(const ZoneColor &p_color, const std::vector<std::pair<float, float> > &p_zones)
    {
        m_zones[p_color] = p_zones;
    }

    std::vector<std::pair<float, float> > RobotSurRail::computeZoneIntervals(const std::vector<Human *> &p_humans,
                                                                             ZoneColor p_color,
                                                                             bool p_inclurePortee) const
    {
        std::vector<std::pair<float, float> > intervals;
        for (const auto &human: p_humans)
        {
            const float radius{
                Human::getSpeed() * getTempsArret() * (p_color == Red ? 1.0f : FACTEUR_MULTIPLICATIF)
                +
                getPortee() * static_cast<float>(p_inclurePortee)
            };
            if (const auto interval = getCircleSegmentInterval(getExtremityPositions(), {human->getPosition(), radius}))
                intervals.push_back(*interval);
        }

        return merge1dIntervals(intervals);
    }

    void RobotSurRail::accept(const IEntityVisitor &p_visitor) const
    {
        p_visitor.visit(*this);
    }

    // todo : change to 'CheckCollisionPointLine()' --> make new helper method 'distancePointSegment()'
    void RobotSurRail::update(const Vector2 &p_mouse)
    {
        const Point center = getPosition();
        const auto &[p1, p2] = getExtremityPositions();

        // (1) Grab: only on the press frame
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            if (CheckCollisionPointCircle(p_mouse, static_cast<Vector2>(p1), m_grabRadius / 12.0f) ||
                CheckCollisionPointCircle(p_mouse, static_cast<Vector2>(p2), m_grabRadius / 12.0f))
            {
                setResizingOrRotating(true);
            } else if (CheckCollisionPointCircle(p_mouse, static_cast<Vector2>(center), m_grabRadius / 12.0f))
            {
                setMovingAll(true);
                setGrabOffset(center.getX() - p_mouse.x, center.getY() - p_mouse.y);
            }
        }

        // (2) Release: robust even if the release frame is missed
        if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        {
            setResizingOrRotating(false);
            setMovingAll(false);
            return;
        }

        // (3) Move / resize
        if (getResizingOrRotating())
        {
            const float dx = p_mouse.x - center.getX();
            const float dy = p_mouse.y - center.getY();
            setLongueur(std::sqrt(dx * dx + dy * dy) * 2.0f);
            setOrientation(std::atan2(dy, dx));
        } else if (getMovingAll())
        {
            setPosition(p_mouse.x + m_grabOffset.x, p_mouse.y + m_grabOffset.y);
        }
    }

    void RobotSurRail::updateSecurityZones(const std::vector<Human *> &p_humans)
    {
        for (const ZoneColor &color: {Yellow, Red})
            setZones(color, computeZoneIntervals(p_humans, color, true));
    }
}
