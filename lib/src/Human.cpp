#include "Human.h"
#include "Utils.h"

namespace Collarobotion
{
    Human::Human(const float p_x, const float p_y, const float p_speed) : Entity(p_x, p_y), m_speed(p_speed) {}
    Human::Human(const Point &p_point, const float p_speed) : Entity(p_point), m_speed(p_speed) {}

    const float &Human::getSpeed() const
    {
        return m_speed;
    }

    void Human::setSpeed(const float p_speed)
    {
        m_speed = p_speed;
    }

    void Human::update(const Vector2 &p_mouse)
    {
        const auto center = static_cast<Vector2>(getPosition());
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointCircle(p_mouse, center, m_grabRadius/12.0f))
        {
            m_isDragging = true;
            m_offset = {center.x - p_mouse.x, center.y - p_mouse.y};
        }
        if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT))
            m_isDragging = false;

        if (m_isDragging)
            setPosition(p_mouse.x + m_offset.getX(), p_mouse.y + m_offset.getY());
    }

    void Human::draw() const
    {
        const Vector2 humansPosToScreen{worldToScreen(getPosition().getX(), getPosition().getY())};
        DrawCircleV(humansPosToScreen, static_cast<float>(m_dotRadius), m_couleur);
        DrawText("human",
                 static_cast<int>(humansPosToScreen.x) + 10,
                 static_cast<int>(humansPosToScreen.y) - 10,
                 18,
                 m_couleur);
    }
}
