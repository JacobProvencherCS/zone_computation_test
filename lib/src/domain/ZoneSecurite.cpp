/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#include <cmath>

#include "domain/ZoneSecurite.h"
#include "domain/RobotSurRail.h"

namespace Collarobotion
{
    /**
     * @brief Une description trop cool.
     * @param p_tLo
     * @param p_tHi
     * @param p_color
     */
    ZoneSecurite::ZoneSecurite(const float &p_tLo, const float &p_tHi, const ZoneColor &p_color) : m_tLo(p_tLo),
        m_tHi(p_tHi), m_color(p_color) {}

    /**
     * @brief Une description trop cool.
     * @return
     */
    float ZoneSecurite::getTLo() const
    {
        return m_tLo;
    }

    /**
     * @brief Une description trop cool.
     * @return
     */
    float ZoneSecurite::getTHi() const
    {
        return m_tHi;
    }

    /**
     * @brief Une description trop cool.
     * @return
     */
    ZoneColor ZoneSecurite::getZoneColor() const
    {
        return m_color;
    }

    /**
     * @brief Une description trop cool.
     * @param p_tHi
     */
    void ZoneSecurite::setTHi(const float p_tHi)
    {
        m_tHi = p_tHi;

        if (m_tHi < m_tLo)
            std::swap(m_tHi, m_tLo);
    }

    /**
     * @brief Une description trop cool.
     * @param p_tLo
     */
    void ZoneSecurite::setTLo(const float p_tLo)
    {
        m_tLo = p_tLo;

        if (m_tHi < m_tLo)
            std::swap(m_tHi, m_tLo);
    }
}
