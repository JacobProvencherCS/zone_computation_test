#include <raylib.h>

#include "view/MainWindow.h"
#include "domain/Utils.h"

namespace Collarobotion
{
    MainWindow::MainWindow(int p_screenWidth, int p_screenHeight) : m_screenWidth(p_screenWidth),
                                                                    m_screenHeight(p_screenHeight)
    {
        InitWindow(m_screenWidth, m_screenHeight, "Zone de danger - segment robot / cercle humain");
        SetTargetFPS(60);
    }

    MainWindow::~MainWindow()
    {
        CloseWindow();
    }

    void MainWindow::draw(const std::vector<const IEntityReadOnly *> &p_entities) const
    {
        m_renderer.drawEntities(p_entities);
    }

    Point MainWindow::getMouseWorld()
    {
        const auto [x, y] = screenToWorld(static_cast<float>(GetMouseX()), static_cast<float>(GetMouseY()));
        return {x, y};
    }

    PointerState MainWindow::getPointerState()
    {
        return {
            getMouseWorld(),
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT),
            IsMouseButtonDown(MOUSE_BUTTON_LEFT)
        };
    }
}
