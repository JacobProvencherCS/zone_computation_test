#include "Scene.h"
#include "RobotSurRail.h"
#include "Human.h"
#include <memory>

int main()
{
    // Attention au nom du namespace s'il contient une faute dans vos entêtes (Collaboration / Collarobotion)
    Collarobotion::Scene app(1920, 1080);

    Collarobotion::Point railPos1{0, 3};

    Collarobotion::Point railPos2{1, 4};

    Collarobotion::Point humanPos1{1.0f, 1.0f};
    Collarobotion::Point humanPos2{0.f, 0.f};

    constexpr float longueur{5.0f};
    constexpr float orientation{0.f};
    constexpr float portee{1.0f};
    constexpr float tempsArret{1.0f};
    constexpr float humanSpeed{2.0f};

    auto rail1 = std::make_unique<Collarobotion::RobotSurRail>(railPos1, longueur, orientation, portee, tempsArret);
    auto rail2 = std::make_unique<Collarobotion::RobotSurRail>(railPos2, longueur, orientation, portee, tempsArret);

    auto human1 = std::make_unique<Collarobotion::Human>(humanPos1, humanSpeed);
    auto human2 = std::make_unique<Collarobotion::Human>(humanPos2, humanSpeed);

    app.addEntity(std::move(rail1));
    app.addEntity(std::move(human1));

    app.addEntity(std::move(rail2));
    app.addEntity(std::move(human2));

    app();

    return 0;
}
