#include "Utils.h"

namespace Collarobotion
{
    Vector2 worldToScreen(const Point &p_point)
    {
        return {m_offsetX + p_point.getX() * m_scale, m_offsetY - p_point.getY() * m_scale};
    }

    Vector2 screenToWorld(const Point &p_point)
    {
        return {(p_point.getX() - m_offsetX) / m_scale, (m_offsetY - p_point.getY()) / m_scale};
    }

    Vector2 worldToScreen(const float wx, const float wy)
    {
        return {m_offsetX + wx * m_scale, m_offsetY - wy * m_scale};
    }

    Vector2 screenToWorld(const float sx, const float sy)
    {
        return {(sx - m_offsetX) / m_scale, (m_offsetY - sy) / m_scale};
    }
}
