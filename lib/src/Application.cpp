#include "Application.h"

/* todo : implement all methods (using what I already handwritten) */

namespace Collarobotion
{
    Application::Application(const int p_screenWidth, const int p_screenHeight) : m_screenWidth(p_screenWidth),
        m_screenHeight(p_screenHeight)
    {
        InitWindow(p_screenWidth, p_screenHeight, "Zone de danger - segment robot / cercle humain");
        SetTargetFPS(60);
    }

    void Application::operator()() const {}

    void Application::showResults(const std::vector<std::unique_ptr<Human> > &p_humans,
                                  const std::vector<std::unique_ptr<Rail> > &p_rails) const
    {
        while (!WindowShouldClose()) {}
        CloseWindow();
    }

    Vector2 Application::worldToScreen(float wx, float wy, float scale, float offsetX, float offsetY) const {}

    Vector2 Application::screenToWorld(float sx, float sy, float scale, float offsetX, float offsetY) const {}

    std::vector<Point *> Application::getPoints() const {}

    void Application::updateMovedPoints(const Vector2 &p_mouse, const std::vector<Point *> *p_points) {}

    void Application::drawEntities() const {}

    void Application::drawHumans() const {}

    void Application::drawRails() const {}

    void Application::drawIntersectionPoints() const {}
}
