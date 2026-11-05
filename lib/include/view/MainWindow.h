#ifndef ZONE_COMPUTATION_TEST_MAINWINDOW_H
#define ZONE_COMPUTATION_TEST_MAINWINDOW_H

#include <vector>

<<<<<<< HEAD:lib/include/view/MainWindow.h
#include "domain/Entity.h"

=======
#include "Entity.h"
>>>>>>> ca7e0a5 (Reussir a faire fonctionner le programme avec le Visitor Pattern):lib/include/MainWindow.h
#include "PointerState.h"
#include "Renderer.h"

namespace Collarobotion
{
    class MainWindow
    {
    public:
        MainWindow(int p_screenWidth, int p_screenHeight);
        ~MainWindow();

        [[nodiscard]] static Point getMouseWorld();
        [[nodiscard]] static PointerState getPointerState();

        void draw(const std::vector<const IEntityReadOnly *> &p_entities) const;

    private:
        int m_screenWidth;
        int m_screenHeight;
        Renderer m_renderer;
    };
}


#endif //ZONE_COMPUTATION_TEST_MAINWINDOW_H
