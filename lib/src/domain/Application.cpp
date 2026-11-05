#include "domain/Application.h"

namespace Collarobotion
{
    Application::Application(const int p_screenWidth,
                             const int p_screenHeight) : m_window(p_screenWidth, p_screenHeight) {}

    void Application::operator()()
    {
        mainloop();
    }

    void Application::addEntity(const Point &p_position, std::uint32_t p_entityId, EntityType p_type) const
    {
        m_controller.addEntityAt(p_position, p_entityId, p_type);
    }

    void Application::mainloop()
    {
        while (!WindowShouldClose())
        {
<<<<<<< HEAD
            m_controller.updateScene(MainWindow::getPointerState());
=======
            m_scene.updateEntities(MainWindow::getPointerState());
>>>>>>> ca7e0a5 (Reussir a faire fonctionner le programme avec le Visitor Pattern)
            m_scene.updateSecurityZones();
            m_window.draw(m_scene.getEntities());
        }
    }
}
