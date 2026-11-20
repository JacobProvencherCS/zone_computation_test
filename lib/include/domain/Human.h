#ifndef ZONE_COMPUTATION_TEST_HUMAN_H
#define ZONE_COMPUTATION_TEST_HUMAN_H

#include "Entity.h"
#include "IHumanReadOnly.h"

namespace Collarobotion
{
    /**
     * @class Human
     * @todo Transferer la methode `update` a l'exterieur du domaine
     * @todo Transferer les attributs m_isDragging, m_offset et m_couleur a l'exterieur du domaine
     * @brief classe representant un humain
     *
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
        inline static float m_speed = 2.0f; // TODO: change variable name to s_speed

        bool m_isDragging = false; // TODO: remove
        Point m_offset{}; // TODO: remove
    };
}


#endif //ZONE_COMPUTATION_TEST_HUMAN_H
