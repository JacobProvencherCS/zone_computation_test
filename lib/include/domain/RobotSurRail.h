#ifndef ZONE_COMPUTATION_TEST_RAIL_H
#define ZONE_COMPUTATION_TEST_RAIL_H

#include <raylib.h>
#include <memory>
#include <vector>
#include <unordered_map>

#include "Entity.h"
#include "Human.h"
#include "IRobotSurRailReadOnly.h"
#include "ZoneSecurite.h"


namespace Collarobotion
{
    /**
     * @class RobotSurRail
     * @brief Classe representant un RobotSurRail dans le cadre du projet Collarobotion
     */
    class RobotSurRail : public Entity, public virtual IRobotSurRailReadOnly
    {
    public:
        explicit RobotSurRail(const Point &p_pos,
                              float p_longueur = 5.0f,
                              float p_orientation = 0.f,
                              float p_portee = 1.0f,
                              float p_tempsArret = 1.0f);

<<<<<<< HEAD:lib/include/domain/RobotSurRail.h
=======
        void update(const PointerState &p_pointer) override;
>>>>>>> ca7e0a5 (Reussir a faire fonctionner le programme avec le Visitor Pattern):lib/include/RobotSurRail.h
        void updateSecurityZones(const std::vector<Human *> &p_humans);
        void accept(const IEntityReadOnlyVisitor &p_visitor) const override;

        [[nodiscard]] float getLongueur() const;
        [[nodiscard]] float getOrientation() const;
        [[nodiscard]] float getPortee() const;
        [[nodiscard]] float getTempsArret() const;

        [[nodiscard]] std::pair<Point, Point> getExtremityPositions() const override;
        [[nodiscard]] const std::vector<std::pair<float, float> > &getZones(const ZoneColor &p_color) const override;

        void setLongueur(float p_longueur);
        void setOrientation(float p_orientation);
        void setPortee(float p_portee);
        void setTempsArret(float p_tempsArret);
<<<<<<< HEAD:lib/include/domain/RobotSurRail.h
=======
        void setResizingOrRotating(bool p_isResizingOrRotating);
        void setMovingAll(bool p_isMovingAll);
        void setGrabOffset(const Point &p_point);
>>>>>>> ca7e0a5 (Reussir a faire fonctionner le programme avec le Visitor Pattern):lib/include/RobotSurRail.h
        void setZones(const ZoneColor &p_color, const std::vector<std::pair<float, float> > &p_zones);

        // TODO `view` methods...
        void update(const PointerState &p_pointer) override;
        void setResizingOrRotating(bool p_isResizingOrRotating);
        void setMovingAll(bool p_isMovingAll);
        void setGrabOffset(const Point &p_point);
        [[nodiscard]] bool getResizingOrRotating() const;
        [[nodiscard]] bool getMovingAll() const;

    private:
        // TODO could be outsourced outside of `RobotSurRail` (e.g. ZoneCalculator)
        std::vector<std::pair<float, float> > computeZoneIntervals(const std::vector<Human *> &p_humans,
                                                                   ZoneColor p_color,
                                                                   bool p_inclurePortee) const;

        float m_longueur;
        float m_orientation;
        float m_portee;
        float m_tempsArret;

        // TODO should be std::unordered_map<ZoneColor, ZoneSecurite>
        // TODO or even cleaner, std::list<ZoneSecurite> #singleLinkedList
        std::unordered_map<ZoneColor, std::vector<std::pair<float, float> > > m_zones;

        // TODO `view` attributes...
        bool m_isResizingOrRotating = false;
        bool m_isMovingAll = false;
<<<<<<< HEAD:lib/include/domain/RobotSurRail.h
        Point m_grabOffset;
=======

        Point m_grabOffset;
        Color m_color{BLACK};

        std::unordered_map<ZoneColor, std::vector<std::pair<float, float> > > m_zones;
>>>>>>> ca7e0a5 (Reussir a faire fonctionner le programme avec le Visitor Pattern):lib/include/RobotSurRail.h
    };
}

#endif //ZONE_COMPUTATION_TEST_RAIL_H
