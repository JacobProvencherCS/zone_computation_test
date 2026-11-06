#ifndef ZONE_COMPUTATION_TEST_CONTROLLER_H
#define ZONE_COMPUTATION_TEST_CONTROLLER_H

#include "domain/Scene.h"
#include "view/MainWindow.h"

namespace Collarobotion
{
    class Application
    {
    public:
        Application(int p_screenWidth, int p_screenHeight);

        void mainloop() const;
        void operator()() const;

        void addEntity(std::unique_ptr<Entity> p_entity);

    private:
        Scene m_scene;
        MainWindow m_window;
    };
}


#endif //ZONE_COMPUTATION_TEST_CONTROLLER_H
