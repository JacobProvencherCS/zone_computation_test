#ifndef ZONE_COMPUTATION_TEST_RAIL_H
#define ZONE_COMPUTATION_TEST_RAIL_H

#include <raylib.h>
#include <memory>
#include <vector>
#include <unordered_map>

#include "Entity.h"
#include "Human.h"
#include "ZoneSecurite.h"


/**
 * @brief Constructs a rail-mounted robot.
 *
 * @param p_pos         Initial position of the robot's center.
 * @param p_longueur    Length of the robot.
 * @param p_orientation Orientation of the robot, in radians.
 * @param p_portee      Reach () of the robot.
 * @param p_tempsArret  Stop time of the robot.
 */
namespace Collarobotion
{
    class RobotSurRail : public Entity
    {
    public:
        explicit RobotSurRail(const Point &p_pos,
                              float p_longueur = 5.0f,
                              float p_orientation = 0.f,
                              float p_portee = 1.0f,
                              float p_tempsArret = 1.0f);

        void update(const PointerState &p_pointer) override;
        void updateSecurityZones(const std::vector<Human *> &p_humans);
        std::vector<std::pair<float, float> > computeZoneIntervals(const std::vector<Human *> &p_humans,
                                                                   ZoneColor p_color,
                                                                   bool p_inclurePortee) const;
        void accept(const IEntityVisitor &p_visitor) const override;


        [[nodiscard]] const float &getLongueur() const;
        [[nodiscard]] const float &getOrientation() const;
        [[nodiscard]] const float &getPortee() const;
        [[nodiscard]] const float &getTempsArret() const;
        [[nodiscard]] std::pair<Point, Point> getExtremityPositions() const;
        [[nodiscard]] const bool &getResizingOrRotating() const;
        [[nodiscard]] const bool &getMovingAll() const;
        [[nodiscard]] const Color &getColor() const;
        [[nodiscard]] const std::vector<std::pair<float, float> > &getZones(const ZoneColor &p_color) const;

        void setLongueur(float p_tempsArret);
        void setOrientation(float p_orientation);
        void setPortee(float p_portee);
        void setTempsArret(float p_tempsArret);
        void setResizingOrRotating(bool p_isResizingOrRotating);
        void setMovingAll(bool p_isMovingAll);
        void setGrabOffset(const Point &p_point);
        void setZones(const ZoneColor &p_color, const std::vector<std::pair<float, float> > &p_zones);

    private:
        float m_longueur;
        float m_orientation;
        float m_portee;
        float m_tempsArret;
        bool m_isResizingOrRotating = false;
        bool m_isMovingAll = false;

        Point m_grabOffset;
        Color m_color{BLACK};

        std::unordered_map<ZoneColor, std::vector<std::pair<float, float> > > m_zones;
    };
}

#endif //ZONE_COMPUTATION_TEST_RAIL_H
