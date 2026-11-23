/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#ifndef ZONE_COMPUTATION_TEST_MAINWINDOW_H
#define ZONE_COMPUTATION_TEST_MAINWINDOW_H

#include <vector>

#include "domain/Entity.h"

#include "PointerState.h"
#include "Renderer.h"

namespace Collarobotion
{
    /**
     * @class MainWindow
     * @brief Une description trop cool.
     */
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
