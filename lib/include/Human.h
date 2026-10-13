#ifndef ZONE_COMPUTATION_TEST_HUMAN_H
#define ZONE_COMPUTATION_TEST_HUMAN_H

#include "Entity.h"
#include "Point.h"
#include "Application.h"

namespace Collarobotion
{
    class Human : public Entity
    {
    public:
        Human(float p_x, float p_y, float p_speed);
        Human(const Point &p_point, float p_speed);

        [[nodiscard]] const float &getSpeed() const;
        void setSpeed(float p_speed);

        void update(const Vector2 &p_mouse) override;
        void draw() const override;

    private:
        float m_speed;
        bool m_isDragging = false;
        Point m_offset{};
        Color m_couleur{BLUE};
    };
}


#endif //ZONE_COMPUTATION_TEST_HUMAN_H
