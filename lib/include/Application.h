#ifndef ZONE_COMPUTATION_TEST_APPLICATION_H
#define ZONE_COMPUTATION_TEST_APPLICATION_H

#include <raylib.h>
#include <vector>
#include <optional>

#include "RobotSurRail.h"
#include "Human.h"

namespace Collarobotion
{
    enum ZoneColor { Red, Yellow, Green };

    class Application
    {
    public:
        Application(int p_screenWidth, int p_screenHeight, float p_facteurMultiplicatif = 2.0f);
        ~Application();

        [[nodiscard]] std::optional<std::pair<float, float> > getCircleSegmentInterval(
            const std::unique_ptr<RobotSurRail> &p_rail,
            const std::unique_ptr<Human> &p_human,
            ZoneColor p_color,
            bool p_inclurePortee
        ) const;

        static std::vector<std::pair<float, float> >
        merge1dIntervals(std::vector<std::pair<float, float> > p_intervals);

        [[nodiscard]] const std::vector<std::unique_ptr<Entity> > &getEntities() const;
        void updateEntities(const Vector2 &p_mouse);

        void drawEntities() const;
        void drawSecurityZones() const;

        void addEntity(std::unique_ptr<Entity> p_entity);
        void removeEntity(std::unique_ptr<Entity> p_entity);

        void showResults();
        void operator()();

    private:
        float m_scale{80.f};
        int m_screenWidth;
        int m_screenHeight;
        float m_offsetX;
        float m_offsetY;
        float m_grabRadius{12.0f};
        int m_dotRadius{6};

        float m_facteurMultiplicatif;
        std::vector<std::unique_ptr<Entity> > m_entities;
        Entity *m_draggedEntity{nullptr};
    };
}


#endif //ZONE_COMPUTATION_TEST_APPLICATION_H
