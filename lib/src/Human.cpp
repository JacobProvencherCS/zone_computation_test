#include "Human.h"

Human::Human(const float p_x, const float p_y, const float p_speed) : Entity(p_x, p_y), m_speed(p_speed) {}
Human::Human(const Point &p_point, const float p_speed) : Entity(p_point), m_speed(p_speed) {}

const float &Human::getSpeed() const
{
    return m_speed;
}

void Human::setSpeed(const float p_speed)
{
    m_speed = p_speed;
}
