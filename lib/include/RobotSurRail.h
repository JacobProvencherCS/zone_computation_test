#ifndef ZONE_COMPUTATION_TEST_RAIL_H
#define ZONE_COMPUTATION_TEST_RAIL_H

#include <raylib.h>
#include <memory>

#include "Point.h"
#include "Entity.h"


/**
 * @brief Constructs a rail-mounted robot.
 *
 * @param p_pos         Initial position of the robot's center.
 * @param p_longueur    Length of the robot.
 * @param p_orientation Orientation of the robot, in radians.
 * @param p_portee      Reach (range) of the robot.
 * @param p_tempsArret  Stop time of the robot.
 */
namespace Collarobotion
{
    class RobotSurRail : public Entity
    {
    public:
        explicit RobotSurRail(const Point &p_pos,
                              float p_longueur,
                              float p_orientation,
                              float p_portee,
                              float p_tempsArret);

        [[nodiscard]] const float &getLongueur() const;
        [[nodiscard]] const float &getOrientation() const;
        [[nodiscard]] const float &getPortee() const;
        [[nodiscard]] const float &getTempsArret() const;
        [[nodiscard]] std::pair<Point, Point> getExtremityPositions() const;
        [[nodiscard]] const bool &getResizingOrRotating() const;
        [[nodiscard]] const bool &getMovingAll() const;

        void setLongueur(float p_tempsArret);
        void setOrientation(float p_orientation);
        void setPortee(float p_portee);
        void setTempsArret(float p_tempsArret);
        void setResizingOrRotating(bool p_isResizingOrRotating);
        void setMovingAll(bool p_isMovingAll);
        void setGrabOffset(float p_x, float p_y);

        void update(const Vector2 &p_mouse) override;
        void draw() const override;

    private:
        float m_longueur;
        float m_orientation;
        float m_portee;
        float m_tempsArret;
        bool m_isResizingOrRotating = false;
        bool m_isMovingAll = false;
        Vector2 m_grabOffset{};
        Color m_color{BLACK};
    };
}

#endif //ZONE_COMPUTATION_TEST_RAIL_H
