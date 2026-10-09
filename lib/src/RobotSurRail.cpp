#include <cmath>
#include "RobotSurRail.h"

RobotSurRail::RobotSurRail(const Point &p_pos,
                           const float p_longueur,
                           const float p_orientation,
                           const float p_portee,
                           const float p_tempsArret) : Entity(p_pos),
                                                       m_longueur(p_longueur),
                                                       m_orientation(p_orientation),
                                                       m_portee(p_portee),
                                                       m_tempsArret(p_tempsArret)
{
    // initialize pointA and pointB according to longueur and orientation

}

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

[[nodiscard]] std::pair<Point, Point> RobotSurRail::getExtremityPositions() const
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
