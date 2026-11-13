#ifndef ZONE_COMPUTATION_TEST_SCENE_H
#define ZONE_COMPUTATION_TEST_SCENE_H

#include <vector>
#include <unordered_map>
#include <memory>

#include "EntityType.h"
#include "Entity.h"
#include "IShapeEditor.h"

namespace Collarobotion
{
    /**
     * @class Scene
     * @brief
     */
    class Scene
    {
    public:
        Scene();
        ~Scene();

        [[nodiscard]] std::vector<const IEntityReadOnly *> getEntities() const;

        void updateEntities(const PointerState &p_pointer) const;
        void updateSecurityZones() const;
        void addEntity(const Point &p_position, std::uint32_t p_entityId, EntityType p_type);
        [[nodiscard]] Entity *selectEntityAt(const Point &p_pointer) const;
        [[nodiscard]] Entity *getEntity(std::uint32_t p_entityId) const;

        std::unique_ptr<IShapeEditor> tryGrabShape(const Point &p_pointer);
        [[nodiscard]] std::unordered_map<std::uint32_t, Entity *> getEntityIdMap() const;

        // void removeEntity(std::unique_ptr<Entity> p_entity);


        template<typename T>
        std::vector<T *> collect() const;

    private:
        std::vector<std::pair<std::uint32_t, std::unique_ptr<Entity> > > m_entities;
    };
}


#endif //ZONE_COMPUTATION_TEST_SCENE_H
