#include "Application.h"

namespace Collarobotion
{
    Application::Application(const int p_screenWidth, const int p_screenHeight) : m_scene(),
        m_window(p_screenWidth, p_screenHeight) {}

    void Application::operator()() const
    {
        update();
    }

    // will become one day `addEntity(pixel coordinate)`
    void Application::addEntity(std::unique_ptr<Entity> p_entity)
    {
        m_scene.addEntity(std::move(p_entity));
    }

    void Application::update() const
    {
        while (!WindowShouldClose())
        {
            m_scene.updateEntities();
            m_scene.updateSecurityZones();

            // TODO : implement the getEntities() method so that it returns List<IEntityReadOnly>
            m_window.draw(m_scene.getEntities());
        }
    }
}
