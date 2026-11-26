/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#include <raylib.h>

#include "view/MainWindow.h"
#include "domain/Utils.h"

namespace Collarobotion
{
    /**
     * @brief Une description trop cool.
     * @param p_screenWidth
     * @param p_screenHeight
     */
    MainWindow::MainWindow(int p_screenWidth, int p_screenHeight) : m_screenWidth(p_screenWidth),
                                                                    m_screenHeight(p_screenHeight)
    {
        InitWindow(m_screenWidth, m_screenHeight, "Zone de danger - segment robot / cercle humain");
        SetTargetFPS(60);
    }

    /**
     * @brief Une description trop cool.
     */
    MainWindow::~MainWindow()
    {
        CloseWindow();
    }

    /**
     * @brief Une description trop cool.
     * @param p_entities
     */
    void MainWindow::draw(const std::vector<const IEntityReadOnly *> &p_entities) const
    {
        m_renderer.drawEntities(p_entities);
    }

    /**
     * @brief Une description trop cool.
     * @return
     */
    Point MainWindow::getMouseWorld()
    {
        const auto [x, y] = pixelToWorldUnit(static_cast<float>(GetMouseX()), static_cast<float>(GetMouseY()));
        return {x, y};
    }

    /**
     * @brief Une description trop cool.
     * @return
     */
    PointerState MainWindow::getPointerState()
    {
        return {
            getMouseWorld(),
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT),
            IsMouseButtonDown(MOUSE_BUTTON_LEFT)
        };
    }
}
