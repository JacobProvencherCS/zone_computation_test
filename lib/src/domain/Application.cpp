#include "domain/Application.h"

namespace Collarobotion
{
    Application::Application(const int p_screenWidth,
                             const int p_screenHeight) : m_window(p_screenWidth, p_screenHeight) {}

    void Application::operator()() const
    {
        mainloop();
    }

    // will become one day `addEntity(pixel coordinate)`
    void Application::addEntity(std::unique_ptr<Entity> p_entity)
    {
        m_scene.addEntity(std::move(p_entity));
    }

    void Application::mainloop() const
    {
        while (!WindowShouldClose())
        {
            m_scene.updateEntities(MainWindow::getPointerState());
            m_scene.updateSecurityZones();
            m_window.draw(m_scene.getEntities());
        }
    }
}
