/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#include <cmath>

#include "domain/RobotSurRail.h"
#include "domain/IEntityReadOnlyVisitor.h"
#include "domain/IEntityEditorVisitor.h"
#include "domain/Scene.h"
#include "domain/Utils.h"
#include "domain/ZoneCalculator.h"

namespace Collarobotion
{
    /**
     * @brief Une description trop cool.
     * @param p_pos
     * @param p_longueur
     * @param p_orientation
     * @param p_portee
     * @param p_tempsArret
     */
    RobotSurRail::RobotSurRail(const Point &p_pos,
                               const float p_longueur,
                               const float p_orientation,
                               const float p_portee,
                               const float p_tempsArret) : Entity(p_pos),
                                                           m_longueur(p_longueur),
                                                           m_orientation(p_orientation),
                                                           m_portee(p_portee),
                                                           m_tempsArret(p_tempsArret) {}

    /**
     * @brief Une description trop cool.
     * @return
     */
    float RobotSurRail::getLongueur() const
    {
        return m_longueur;
    }

    /**
     * @brief Une description trop cool.
     * @return
     */
    float RobotSurRail::getOrientation() const
    {
        return m_orientation;
    }

    /**
     * @brief Une description trop cool.
     * @return
     */
    float RobotSurRail::getPortee() const
    {
        return m_portee;
    }

    /**
     * @brief Une description trop cool.
     * @return
     */
    float RobotSurRail::getTempsArret() const
    {
        return m_tempsArret;
    }

    /**
     * @brief Une description trop cool.
     * @param p_color
     * @return
     */
    const std::vector<ZoneSecurite> &RobotSurRail::getZones(const ZoneColor &p_color) const
    {
        return m_zones.at(p_color);
    }

    /**
     * @brief Une description trop cool.
     * @return
     */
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

    /**
     * @brief Une description trop cool.
     * @param p_longueur
     */
    void RobotSurRail::setLongueur(const float p_longueur)
    {
        m_longueur = p_longueur;
    }

    /**
     * @brief Une description trop cool.
     * @param p_orientation
     */
    void RobotSurRail::setOrientation(const float p_orientation)
    {
        m_orientation = p_orientation;
    }

    /**
     * @brief Une description trop cool.
     * @param p_portee
     */
    void RobotSurRail::setPortee(const float p_portee)
    {
        m_portee = p_portee;
    }

    /**
     * @brief Une description trop cool.
     * @param p_tempsArret
     */
    void RobotSurRail::setTempsArret(const float p_tempsArret)
    {
        m_tempsArret = p_tempsArret;
    }

    /**
     * @brief Une description trop cool.
     * @param p_color
     * @param p_zones
     */
    void RobotSurRail::setZones(const ZoneColor &p_color, const std::vector<ZoneSecurite> &p_zones)
    {
        m_zones[p_color] = p_zones;
    }

    /**
     * @brief Une description trop cool.
     * @param p_visitor
     */
    void RobotSurRail::accept(const IEntityReadOnlyVisitor &p_visitor) const
    {
        p_visitor.visit(*this);
    }

    /**
     * @brief Une description trop cool.
     * @param p_visitor
     */
    void RobotSurRail::accept(IEntityEditorVisitor &p_visitor)
    {
        p_visitor.visit(*this);
    }

    /**
     * @brief Une description trop cool.
     * @param p_humans
     */
    void RobotSurRail::updateSecurityZones(const std::vector<Human *> &p_humans)
    {
        const ZoneCalculator calculator;
        for (const ZoneColor &color: {Yellow, Red})
            setZones(color, calculator(*this, p_humans, color));
    }
}
