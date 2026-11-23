/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#ifndef ZONE_COMPUTATION_TEST_HUMAN_H
#define ZONE_COMPUTATION_TEST_HUMAN_H

#include "Entity.h"
#include "IHumanReadOnly.h"

namespace Collarobotion
{
    /**
     * @class Human
     * @brief Class representing a human
     * @note The goal is to keep every domain class as lean as possible (respect the <b>Single Responsibility Principle</b> please)
     */
    class Human : public Entity, public virtual IHumanReadOnly
    {
    public:
        Human(float p_x, float p_y);
        explicit Human(const Point &p_point);

        static const float &getSpeed();
        static void setSpeed(float p_speed);

        void accept(const IEntityReadOnlyVisitor &p_visitor) const override;
        void accept(IEntityEditorVisitor &p_visitor) override;

    private:
        inline static float s_speed = 2.0f;
    };
}


#endif //ZONE_COMPUTATION_TEST_HUMAN_H
