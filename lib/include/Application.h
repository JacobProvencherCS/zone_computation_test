#ifndef ZONE_COMPUTATION_TEST_APPLICATION_H
#define ZONE_COMPUTATION_TEST_APPLICATION_H

#include <raylib.h>
#include <vector>
#include "Rail.h"
#include "Human.h"

namespace Collarobotion
{
    enum ZoneColor { Red, Yellow, Green };

    class Application
    {
    public:
        Application(int p_screenWidth, int p_screenHeight, float p_facteurMultiplicatif = 2.0f);
        ~Application() = default;

        [[nodiscard]] std::vector<Vector2> getCircleSegmentIntersectionPoints(const std::unique_ptr<Rail> &p_rail,
                                                                              const std::unique_ptr<Human> &p_human,
                                                                              ZoneColor p_color,
                                                                              bool p_inclurePortee) const;

        [[nodiscard]] std::vector<std::vector<Vector2> > getAllIntersectionPoints(
            const std::unique_ptr<Rail> &p_rail,
            ZoneColor p_color
        ) const;

        static std::vector<std::vector<float> > merge1dIntervals(std::vector<std::vector<float> > p_intervals);
        static std::vector<std::vector<Vector2> > merge2dIntervals(std::vector<std::vector<Vector2> > &p_intervals);
        [[nodiscard]] Vector2 worldToScreen(float wx, float wy) const;
        [[nodiscard]] Vector2 screenToWorld(float sx, float sy) const;

        [[nodiscard]] std::vector<Point *> getObjectPoints() const;
        void updateMovedPoints(const Vector2 &p_mouse, const std::vector<Point *> &p_points);

        void drawEntities() const;
        void drawHumans() const;
        void drawRails() const;
        void drawIntersectionPoints() const;

        void addRail(std::unique_ptr<Rail> p_rail);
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
        std::vector<std::unique_ptr<Rail> > m_rails;
        std::vector<std::unique_ptr<Human> > m_humans;
        Point *m_draggedPoint{nullptr};
    };
}


#endif //ZONE_COMPUTATION_TEST_APPLICATION_H
