#include <iostream>
#include "Application.h"

namespace Collarobotion
{
    Application::Application(int p_screenWidth, int p_screenHeight) : m_screenWidth(p_screenWidth),
                                                                      m_screenHeight(p_screenHeight)
    {
        InitWindow(p_screenWidth, p_screenHeight, "Zone de danger - segment robot / cercle humain");
        SetTargetFPS(60);
    }

    void Application::showResults(const std::vector<std::unique_ptr<Human> > &p_humans,
                                  const std::vector<std::unique_ptr<Rail> > &p_rails) const
    {
        while (!WindowShouldClose())
        {

        }
        CloseWindow();
    }
}
