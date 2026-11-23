/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#include <algorithm>
#include <ranges>

#include "domain/Scene.h"
#include "domain/Human.h"
#include "domain/RobotSurRail.h"
#include "domain/IShapeEditor.h"
#include "domain/ShapeEditorVisitor.h"
#include "domain/EntityFactory.h"
#include "domain/Utils.h"

namespace Collarobotion
{
    /**
     * @brief Une description trop cool.
     */
    Scene::Scene() = default;

    /**
     * @brief Une description trop cool.
     */
    Scene::~Scene() = default;

    /**
     * @brief Une description trop cool.
     * @return
     */
    std::vector<const IEntityReadOnly *> Scene::getEntities() const
    {
        std::vector<const IEntityReadOnly *> view;
        view.reserve(m_entities.size());

        // m_entities est vector<pair<id, unique_ptr<Entity>>>
        for (const auto &entityPtr: m_entities | std::views::values)
            view.push_back(entityPtr.get());

        return view;
    }

    /**
     * @brief Une description trop cool.
     * @param p_position
     * @param p_entityId
     * @param p_type
     */
    void Scene::addEntityAt(const Point &p_position, std::uint32_t p_entityId, EntityType p_type)
    {
        m_entities.emplace_back(p_entityId, EntityFactory::create(p_type, p_position));
    }

    /**
     * @brief Une description trop cool.
     * @param p_entityId
     * @return
     */
    bool Scene::removeEntity(const std::uint32_t p_entityId)
    {
        for (auto it = m_entities.begin(); it != m_entities.end(); ++it)
            if (it->first == p_entityId)
            {
                m_entities.erase(it);
                return true;
            }
        return false;
    }

    /**
     * @brief Une description trop cool.
     * @param p_pointer
     * @return
     */
    Entity *Scene::selectEntityAt(const Point &p_pointer) const
    {
        for (const auto &entityPtr: m_entities | std::views::values)
            if (isCollision(entityPtr->getPosition() - p_pointer, k_grabRadius))
                return entityPtr.get();

        return nullptr;
    }

    /**
     * @brief Methode qui verifie si la souris est en train d'essayer de grab un cote "grabbable" d'une entité
     * @param p_pointer
     * @return
     */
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

    /**
     * @brief Methode qui retourne un pointeur de l'entité associée à l'ID p_entityId
     * @param p_entityId
     * @return
     */
    Entity *Scene::getEntity(const std::uint32_t p_entityId) const
    {
        if (std::unordered_map<std::uint32_t, Entity *> entityIdToEntityPtrMap = getEntityIdMap();
            entityIdToEntityPtrMap.contains(p_entityId))
            return entityIdToEntityPtrMap[p_entityId];

        return nullptr;
    }

    /**
     * @brief Une description trop cool.
     * @return
     */
    std::unordered_map<std::uint32_t, Entity *> Scene::getEntityIdMap() const
    {
        std::unordered_map<std::uint32_t, Entity *> result;

        for (const auto &[id, entityPtr]: m_entities)
            result[id] = entityPtr.get();

        return result;
    }

    /**
     * @brief Une description trop cool.
     * @tparam T
     * @return
     */
    template<typename T>
    std::vector<T *> Scene::collect() const
    {
        std::vector<T *> view;
        for (const auto &entityPtr: m_entities | std::views::values)
            if (auto *typed = dynamic_cast<T *>(entityPtr.get()))
                view.push_back(typed);

        return view;
    }

    /**
     * @brief Une description trop cool.
     */
    void Scene::updateSecurityZones() const
    {
        const std::vector<Human *> humans = collect<Human>();
        for (auto *robotSurRail: collect<RobotSurRail>())
            robotSurRail->updateSecurityZones(humans);
    }
}
