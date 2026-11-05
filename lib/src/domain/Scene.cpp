#include <algorithm>


#include <ranges>

#include "domain/Scene.h"
#include "domain/Human.h"
#include "domain/RobotSurRail.h"
#include "domain/IShapeEditor.h"
#include "domain/ShapeEditorVisitor.h"
#include "domain/EntityFactory.h"

namespace Collarobotion
{
    Scene::Scene() = default;

    Scene::~Scene() = default;

    std::vector<const IEntityReadOnly *> Scene::getEntities() const
    {
        std::vector<const IEntityReadOnly *> view;
        view.reserve(m_entities.size());
<<<<<<< HEAD

        // m_entities est vector<pair<id, unique_ptr<Entity>>>
        for (const auto &entityPtr: m_entities | std::views::values)
            view.push_back(entityPtr.get());
=======
        for (const auto &entity: m_entities)
            view.push_back(entity.get());
>>>>>>> ca7e0a5 (Reussir a faire fonctionner le programme avec le Visitor Pattern)

        return view;
    }

    void Scene::addEntity(const Point &p_position, std::uint32_t p_entityId, EntityType p_type)
    {
        m_entities.emplace_back(p_entityId, EntityFactory::create(p_type, p_position));
    }

<<<<<<< HEAD
    std::unique_ptr<IShapeEditor> Scene::tryGrabShape(const Point &p_pointer)
    {
        ShapeEditorVisitor visitor(p_pointer);
        for (auto &[_, entityPtr]: std::views::reverse(m_entities))
        {
            entityPtr->accept(visitor);
            if (auto editor = visitor.getResult())
                return editor;
        }
        return nullptr;
    }

    Entity *Scene::findEntityAt(const std::uint32_t p_entityId) const
    {
        if (std::unordered_map<std::uint32_t, Entity *> entityIdToEntityPtrMap = getEntityIdMap();
            entityIdToEntityPtrMap.contains(p_entityId))
            return entityIdToEntityPtrMap[p_entityId];

        return nullptr;
    }

    std::unordered_map<std::uint32_t, Entity *> Scene::getEntityIdMap() const
    {
        std::unordered_map<std::uint32_t, Entity *> result;

        for (const auto &[id, entityPtr]: m_entities)
            result[id] = entityPtr.get();

        return result;
    }

    void Scene::updateEntities(const PointerState &p_pointer) const
    {
        for (const auto &entityPtr: m_entities | std::views::values)
            entityPtr->update(p_pointer);
=======
    void Scene::updateEntities(const PointerState &p_pointer) const
    {
        for (const auto &entity: m_entities)
            entity->update(p_pointer);
>>>>>>> ca7e0a5 (Reussir a faire fonctionner le programme avec le Visitor Pattern)
    }

    template<typename T>
    std::vector<T *> Scene::collect() const
    {
        std::vector<T *> view;
<<<<<<< HEAD
        for (const auto &entityPtr: m_entities | std::views::values)
            if (auto *typed = dynamic_cast<T *>(entityPtr.get()))
=======
        for (const auto &entity: m_entities)
            if (auto *typed = dynamic_cast<T *>(entity.get()))
>>>>>>> ca7e0a5 (Reussir a faire fonctionner le programme avec le Visitor Pattern)
                view.push_back(typed);

        return view;
    }

    void Scene::updateSecurityZones() const
    {
        const std::vector<Human *> humans = collect<Human>();
        for (auto *robotSurRail: collect<RobotSurRail>())
            robotSurRail->updateSecurityZones(humans);
    }
}
