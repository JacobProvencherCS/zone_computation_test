#include <algorithm>
#include <cmath>

#include "Scene.h"

namespace Collarobotion
{
    Scene::Scene(int p_screenWidth, int p_screenHeight, float p_facteurMultiplicatif)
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

    void Scene::operator()()
    {
        run();
    }

    void Scene::run()
    {
        while (!WindowShouldClose())
            update();
    }

    void Scene::update()
    {
        updateEntities();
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

    void Scene::updateEntities()
    {
        const Vector2 mouse{GetMousePosition()};
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
            for (const auto &entity: m_entities)
                entity->update(mouse);
    }

    void Scene::updateSecurityZones()
    {
        std::vector<Human*> humans;
        std::vector<RobotSurRail*> robotSurRails;

        for (auto &entity: m_entities)
        {
            if (auto* human = dynamic_cast<Human*>(entity.get()))
                humans.push_back(human);
            else if (auto* robotSurRail = dynamic_cast<RobotSurRail*>(entity.get()))
                robotSurRails.push_back(robotSurRail);
        }

        for (const auto* robotSurRail : robotSurRails)
            for (auto &zone: robotSurRail->getZones())
                zone.update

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
