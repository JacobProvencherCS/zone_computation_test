/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#include "domain/Application.h"

namespace Collarobotion
{
    /**
     * @brief Une description trop cool.
     * @param p_screenWidth
     * @param p_screenHeight
     */
    Application::Application(const int p_screenWidth,
                             const int p_screenHeight) : m_window(p_screenWidth, p_screenHeight) {}

    /**
     * @brief
     */
    void Application::operator()()
    {
        mainloop();
    }

    /**
     * @brief Une description trop cool.
     * @param p_position
     * @param p_entityId
     * @param p_type
     */
    void Application::addEntity(const Point &p_position, std::uint32_t p_entityId, const EntityType p_type) const
    {
        m_controller.addEntityAt(p_position, p_entityId, p_type);
    }

    /**
     * @brief Une description trop cool.
     */
    void Application::mainloop()
    {
        while (!WindowShouldClose())
        {
            m_controller.updateScene(MainWindow::getPointerState());
            m_scene.updateSecurityZones();
            m_window.draw(m_scene.getEntities());
        }
    }
}
