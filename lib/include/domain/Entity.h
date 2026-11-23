/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#ifndef ZONE_COMPUTATION_TEST_ENTITY_H
#define ZONE_COMPUTATION_TEST_ENTITY_H


#include "IEntityReadOnly.h"
#include "IEntity.h"

#include "view/PointerState.h"

namespace Collarobotion
{
    /**
     * @class Entity
     * @brief Parent class for all complex domain objects.
     */
    class Entity : public virtual IEntityReadOnly, public virtual IEntity
    {
    public:
        ~Entity() override = default;
        explicit Entity(const Point &p_point);
        explicit Entity(float x, float y);

        [[nodiscard]] const Point &getPosition() const override;

        void setPosition(const Point &p_point);
        void setPosition(float p_x, float p_y);
        void setX(float p_x);
        void setY(float p_y);

        void accept(const IEntityReadOnlyVisitor &p_visitor) const override = 0;
        void accept(IEntityEditorVisitor &p_visitor) override = 0;

    private:
        Point m_position;
    };
}


#endif //ZONE_COMPUTATION_TEST_ENTITY_H
