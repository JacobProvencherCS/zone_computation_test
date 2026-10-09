#ifndef ZONE_COMPUTATION_TEST_RAIL_H
#define ZONE_COMPUTATION_TEST_RAIL_H

#include "Point.h"
#include "Entity.h"
#include <memory>

#include "raylib.h"

/**
 * @brief Constructs a rail-mounted robot.
 *
 * @param p_pos         Initial position of the robot's center.
 * @param p_longueur    Length of the robot.
 * @param p_orientation Orientation of the robot, in radians.
 * @param p_portee      Reach (range) of the robot.
 * @param p_tempsArret  Stop time of the robot.
 */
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

    void setLongueur(float p_tempsArret);
    void setOrientation(float p_orientation);
    void setPortee(float p_portee);
    void setTempsArret(float p_tempsArret);

private:
    float m_longueur;
    float m_orientation;
    float m_portee;
    float m_tempsArret;
};

#endif //ZONE_COMPUTATION_TEST_RAIL_H
