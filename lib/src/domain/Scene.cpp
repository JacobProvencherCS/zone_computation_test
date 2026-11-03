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

    const std::vector<std::unique_ptr<IEntityReadOnly> > &Scene::getEntities() const
    {


        // return m_entities;
    }

    void Scene::addEntity(std::unique_ptr<Entity> p_entity)
    {
        m_entities.push_back(std::move(p_entity));
    }

    void Scene::updateEntities() const
    {
        const Vector2 mouse = screenToWorld(static_cast<float>(GetMouseX()), static_cast<float>(GetMouseY()));
        for (const auto &entity: m_entities)
            entity->update(mouse);
    }

    void Scene::updateSecurityZones() const
    {
        std::vector<Human *> humans;
        std::vector<RobotSurRail *> robotSurRails;

        for (auto &entity: m_entities)
        {
            if (auto *human = dynamic_cast<Human *>(entity.get()))
                humans.push_back(human);
            else if (auto *robotSurRail = dynamic_cast<RobotSurRail *>(entity.get()))
                robotSurRails.push_back(robotSurRail);
        }

        for (auto *robotSurRail: robotSurRails)
            robotSurRail->updateSecurityZones(humans);
    }
}
