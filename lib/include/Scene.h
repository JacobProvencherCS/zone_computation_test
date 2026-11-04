#ifndef ZONE_COMPUTATION_TEST_APPLICATION_H
#define ZONE_COMPUTATION_TEST_APPLICATION_H

#include <vector>
#include <memory>

#include "Entity.h"

namespace Collarobotion
{
    class Scene
    {
    public:
        Scene();
        ~Scene();

        [[nodiscard]] const std::vector<std::unique_ptr<Entity> > &getEntities() const;

        void updateEntities(const Vector2 &p_newPosition) const;
        void updateSecurityZones() const;
        void addEntity(std::unique_ptr<Entity> p_entity);
        void removeEntity(std::unique_ptr<Entity> p_entity);

    private:
        std::vector<std::unique_ptr<Entity> > m_entities;
    };
}


#endif //ZONE_COMPUTATION_TEST_APPLICATION_H
