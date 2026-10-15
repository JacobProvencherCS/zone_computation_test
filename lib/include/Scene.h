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

    class Scene
    {
    public:
        Scene(int p_screenWidth, int p_screenHeight, float p_facteurMultiplicatif = 2.0f);
        ~Scene();

        void update();
        [[nodiscard]] const std::vector<std::unique_ptr<Entity> > &getEntities() const;
        void updateEntities();
        void updateSecurityZones();
        void drawEntities() const;
        void addEntity(std::unique_ptr<Entity> p_entity);
        void removeEntity(std::unique_ptr<Entity> p_entity);

        void run();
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
