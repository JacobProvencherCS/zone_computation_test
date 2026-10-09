#ifndef ZONE_COMPUTATION_TEST_HUMAN_H
#define ZONE_COMPUTATION_TEST_HUMAN_H

#include "Entity.h"
#include "Point.h"

class Human : public Entity
{
public:
    Human(float p_x, float p_y, float p_speed);
    Human(const Point &p_point, float p_speed);
    [[nodiscard]] const float &getSpeed() const;
    void setSpeed(float p_speed);

private:
    float m_speed;
};

#endif //ZONE_COMPUTATION_TEST_HUMAN_H
