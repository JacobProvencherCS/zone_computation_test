#include "Human.h"
#include "Utils.h"

namespace Collarobotion
{
    Human::Human(const float p_x, const float p_y) : Entity(p_x, p_y) {}
    Human::Human(const Point &p_point) : Entity(p_point) {}

    const float &Human::getSpeed()
    {
        return m_speed;
    }

    const Color &Human::getColor() const
    {
        return m_couleur;
    }

    void Human::setSpeed(const float p_speed)
    {
        m_speed = p_speed;
    }

    void Human::update(const Vector2 &p_mouseClick)
    {
        const auto currentPosition = static_cast<Vector2>(getPosition());
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
            CheckCollisionPointCircle(p_mouseClick, currentPosition, m_grabRadius / 12.0f))
        {
            m_isDragging = true;
            m_offset = {currentPosition.x - p_mouseClick.x, currentPosition.y - p_mouseClick.y};
        }
        if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT))
            m_isDragging = false;

        if (m_isDragging)
            setPosition(p_mouseClick.x + m_offset.getX(), p_mouseClick.y + m_offset.getY());
    }

    void Human::accept(const IEntityVisitor &p_visitor) const
    {
        p_visitor.visit(*this);
    }

    // void Human::draw() const
    // {
    //     const Vector2 humansPosToScreen{worldToScreen(getPosition().getX(), getPosition().getY())};
    //     DrawCircleV(humansPosToScreen, static_cast<float>(m_dotRadius), m_couleur);
    //     DrawText("human",
    //              static_cast<int>(humansPosToScreen.x) + 10,
    //              static_cast<int>(humansPosToScreen.y) - 10,
    //              18,
    //              m_couleur);
    // }

}
