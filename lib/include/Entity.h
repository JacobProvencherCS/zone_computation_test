#ifndef ZONE_COMPUTATION_TEST_ENTITY_H
#define ZONE_COMPUTATION_TEST_ENTITY_H


#include "IEntityReadOnly.h"

namespace Collarobotion
{
    class Entity : public IEntityReadOnly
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

        virtual void update(const Vector2 &p_mouse) = 0;
        void accept(const IEntityVisitor &p_visitor) const override = 0;

        // virtual void draw() const = 0;

    protected:
        float m_grabRadius{1.0f};
        int m_dotRadius{6};

    private:
        Point m_point;
    };
}


#endif //ZONE_COMPUTATION_TEST_ENTITY_H
