#include <algorithm>
#include <cmath>

#include "Scene.h"
#include "Human.h"
#include "RobotSurRail.h"
#include "Utils.h"

namespace Collarobotion
{
    Scene::Scene() = default;

    Scene::~Scene() = default;

    std::vector<const IEntityReadOnly *> Scene::getEntities() const
    {
        std::vector<const IEntityReadOnly *> view;
        view.reserve(m_entities.size());
        for (const auto &entity: m_entities)
            view.push_back(entity.get());

        return view;
    }

    void Scene::addEntity(std::unique_ptr<Entity> p_entity)
    {
        m_entities.push_back(std::move(p_entity));
    }

    void Scene::updateEntities(const PointerState &p_pointer) const
    {
        for (const auto &entity: m_entities)
            entity->update(p_pointer);
    }

    template<typename T>
    std::vector<T *> Scene::collect() const
    {
        std::vector<T *> view;
        for (const auto &entity: m_entities)
            if (auto *typed = dynamic_cast<T *>(entity.get()))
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
