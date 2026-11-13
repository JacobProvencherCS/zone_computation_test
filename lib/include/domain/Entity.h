#ifndef ZONE_COMPUTATION_TEST_ENTITY_H
#define ZONE_COMPUTATION_TEST_ENTITY_H


#include "IEntityReadOnly.h"
#include "view/PointerState.h"

namespace Collarobotion
{
    /**
     * @brief classe parent de tous les objets du domaine du projet
     */
    class Entity : public virtual IEntityReadOnly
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

        // virtual void update(const PointerState &p_pointer) = 0;
        void accept(const IEntityReadOnlyVisitor &p_visitor) const override = 0;
        void accept(IEntityEditorVisitor &p_visitor) override = 0;

    private:
        Point m_position;
    };
}


#endif //ZONE_COMPUTATION_TEST_ENTITY_H
