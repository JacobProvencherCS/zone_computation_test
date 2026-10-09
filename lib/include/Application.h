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

        [[nodiscard]] Vector2 worldToScreen(const Point &p_point) const;
        [[nodiscard]] Vector2 screenToWorld(const Point &p_point) const;

        [[nodiscard]] Vector2 worldToScreen(float wx, float wy) const;
        [[nodiscard]] Vector2 screenToWorld(float sx, float sy) const;

        [[nodiscard]] std::vector<Entity *> getEntities() const;
        void updateMovedEntities(const Vector2 &p_mouse, const std::vector<Entity *> &p_entities);

        void drawEntities() const;
        void drawHumans() const;
        void drawRails() const;
        void drawSecurityZones() const;

        void addRail(std::unique_ptr<RobotSurRail> p_rail);
        void addHuman(std::unique_ptr<Human> p_human);

        void showResults();
        void operator()();

    private:
        float m_scale{80.f};
        int m_screenWidth{};
        int m_screenHeight{};
        float m_offsetX{static_cast<float>(m_screenWidth) / 2.0f - 150.0f};
        float m_offsetY{static_cast<float>(m_screenHeight) / 2.0f + 50.0f};
        float m_grabRadius{12.0f};
        int m_dotRadius{6};

        float m_facteurMultiplicatif;
        std::vector<std::unique_ptr<RobotSurRail> > m_rails;
        std::vector<std::unique_ptr<Human> > m_humans;
        Entity *m_draggedEntity{nullptr};
    };
}


#endif //ZONE_COMPUTATION_TEST_APPLICATION_H
