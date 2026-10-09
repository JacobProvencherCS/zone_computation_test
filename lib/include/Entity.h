#ifndef ZONE_COMPUTATION_TEST_ENTITY_H
#define ZONE_COMPUTATION_TEST_ENTITY_H


#include "Point.h"

class Entity
{
public:
    explicit Entity(const Point &p_point);
    explicit Entity(float x, float y);
    [[nodiscard]] const Point &getPosition() const;
    void setPosition(const Point &p_point);
    void setPosition(float p_x, float p_y);
    void setX(float p_x);
    void setY(float p_y);

private:
    Point m_point;
};


#endif //ZONE_COMPUTATION_TEST_ENTITY_H
