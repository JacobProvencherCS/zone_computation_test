#ifndef ZONE_COMPUTATION_TEST_HUMAN_H
#define ZONE_COMPUTATION_TEST_HUMAN_H

#include "Entity.h"

namespace Collarobotion
{
    /**
     * @class Human
     * @todo Transferer la methode `update` a l'exterieur du domaine
     * @todo Transferer les attributs m_isDragging, m_offset et m_couleur a l'exterieur du domaine
     * @brief classe representant un humain
     *
     */
    class Human : public Entity
    {
    public:
        Human(float p_x, float p_y);
        explicit Human(const Point &p_point);

        static const float &getSpeed();
        static void setSpeed(float p_speed);
        void accept(const IEntityVisitor &p_visitor) const override;

        void update(const PointerState &p_pointer) override;
        [[nodiscard]] const Color &getColor() const;

    private:
        inline static float m_speed = 2.0f;

        bool m_isDragging = false;
        Point m_offset{};
        Color m_couleur{BLUE};
    };
}


#endif //ZONE_COMPUTATION_TEST_HUMAN_H
