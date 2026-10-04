#include "Application.h"
#include <memory>

int main()
{
    // Attention au nom du namespace s'il contient une faute dans vos entêtes (Collaboration / Collarobotion)
    Collarobotion::Application app(1920, 1080);

    constexpr Point railPos1{0, 3};
    constexpr Point railPos2{5, 2};

    constexpr Point railPos3{1, 7};
    constexpr Point railPos4{4, 6};

    constexpr Point humanPos1{1.0f, 1.0f};
    constexpr Point humanPos2{2.5f, 2.5f};
    constexpr float portee{1.0f};
    constexpr float tempsArret{1.0f};
    constexpr float humanSpeed{2.0f};

    // Chaque rail reçoit son propre unique_ptr<Robot>
    auto robot1 = std::make_unique<Robot>(portee, tempsArret);
    auto robot2 = std::make_unique<Robot>(portee, tempsArret);

    auto rail1 = std::make_unique<Rail>(railPos1, railPos2, std::move(robot1));
    auto rail2 = std::make_unique<Rail>(railPos3, railPos4, std::move(robot2));

    auto human1 = std::make_unique<Human>(humanPos1, humanSpeed);
    auto human2 = std::make_unique<Human>(humanPos2, humanSpeed);

    app.addRail(std::move(rail1));
    app.addHuman(std::move(human1));

    app.addRail(std::move(rail2));
    app.addHuman(std::move(human2));

    app();

    return 0;
}
