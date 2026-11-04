#include <raylib.h>

#include "MainWindow.h"

#include "Utils.h"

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

    void MainWindow::draw(const std::vector<std::unique_ptr<IEntityReadOnly> > &p_entities) const
    {
        m_renderer.drawEntities(p_entities);
    }

    Vector2 MainWindow::getMouseWorld()
    {
        return screenToWorld(static_cast<float>(GetMouseX()), static_cast<float>(GetMouseY()));
    }
}
