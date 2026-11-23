/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#ifndef ZONE_COMPUTATION_TEST_APPLICATION_H
#define ZONE_COMPUTATION_TEST_APPLICATION_H

#include "domain/Scene.h"
#include "view/MainWindow.h"
#include "domain/Controller.h"

namespace Collarobotion
{
    /**
     * @class Application
     * @brief Class that represents the application main entry point
     */
    class Application
    {
    public:
        Application(int p_screenWidth, int p_screenHeight);

        void mainloop();
        void operator()();

        void addEntity(const Point &p_position, std::uint32_t p_entityId, EntityType p_type) const;

    private:
        Scene m_scene;
        MainWindow m_window;
        Controller m_controller{&m_scene};
    };
}


#endif // ZONE_COMPUTATION_TEST_APPLICATION_H
