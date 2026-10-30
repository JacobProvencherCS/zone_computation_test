#include <algorithm>
#include <cmath>

#include "Scene.h"
#include "Human.h"
#include "RobotSurRail.h"
#include "Utils.h"

namespace Collarobotion
{
    Scene::Scene(const int p_screenWidth, const int p_screenHeight, const float p_facteurMultiplicatif)
        : m_screenWidth(p_screenWidth),
          m_screenHeight(p_screenHeight),
          m_offsetX(static_cast<float>(m_screenWidth) / 2.0f - 150.0f),
          m_offsetY(static_cast<float>(m_screenHeight) / 2.0f + 50.0f),
          m_facteurMultiplicatif(p_facteurMultiplicatif)
    {
        InitWindow(p_screenWidth, p_screenHeight, "Zone de danger - segment robot / cercle humain");
        SetTargetFPS(60);
    }

    Scene::~Scene()
    {
        CloseWindow();
    }

    void Scene::operator()() const
    {
        run();
    }

    void Scene::run() const
    {
        while (!WindowShouldClose())
            update();
    }

    void Scene::update() const
    {
        updateEntities();
        updateSecurityZones();
        drawEntities();
    }

    const std::vector<std::unique_ptr<Entity> > &Scene::getEntities() const
    {
        return m_entities;
    }

    void Scene::addEntity(std::unique_ptr<Entity> p_entity)
    {
        m_entities.push_back(std::move(p_entity));
    }

    void Scene::updateEntities() const
    {
        const Vector2 mouse = screenToWorld(static_cast<float>(GetMouseX()),
                                            static_cast<float>(GetMouseY()));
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

    void Scene::drawEntities() const
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        for (auto &entity: m_entities)
            entity->draw();

        EndDrawing();
    }
}
