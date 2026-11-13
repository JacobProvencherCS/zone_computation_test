#include <raylib.h>
#include <cmath>

#include "domain/ZoneSecurite.h"
#include "domain/RobotSurRail.h"
#include "domain/Scene.h"
#include "domain/Utils.h"

namespace Collarobotion
{
    ZoneSecurite::ZoneSecurite(const float &p_tLo, const float &p_tHi, const ZoneColor &p_color) : m_tLo(p_tLo),
        m_tHi(p_tHi), m_color(p_color) {}

    ZoneSecurite::~ZoneSecurite() = default;

    float ZoneSecurite::getTLo() const
    {
        return m_tLo;
    }

    float ZoneSecurite::getTHi() const
    {
        return m_tHi;
    }

    ZoneColor ZoneSecurite::getZoneColor() const
    {
        return m_color;
    }

    void ZoneSecurite::setTHi(const float p_tHi)
    {
        m_tHi = p_tHi;

        if (m_tHi < m_tLo)
            std::swap(m_tHi, m_tLo);
    }

    void ZoneSecurite::setTLo(const float p_tLo)
    {
        m_tLo = p_tLo;

        if (m_tHi < m_tLo)
            std::swap(m_tHi, m_tLo);
    }
}
