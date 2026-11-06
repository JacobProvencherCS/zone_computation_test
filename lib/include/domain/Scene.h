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

        [[nodiscard]] std::vector<const IEntityReadOnly *> getEntities() const;

        void updateEntities(const PointerState &p_pointer) const;
        void updateSecurityZones() const;
        void addEntity(std::unique_ptr<Entity> p_entity);

        // void removeEntity(std::unique_ptr<Entity> p_entity);

        template<typename T>
        std::vector<T *> collect() const;

    private:
        std::vector<std::unique_ptr<Entity> > m_entities;
    };
}


#endif //ZONE_COMPUTATION_TEST_APPLICATION_H
