#include "Application.h"


int main()
{
    Collarobotion::Application app(900, 700);

    constexpr Point railPos1{0, 3};
    constexpr Point railPos2{5, 2};
    constexpr Point humanPos1{1.0f, 1.0f};
    constexpr Point humanPos2{2.5f, 2.5f};
    constexpr float portee{1.0f};
    constexpr float tempsArret{1.0f};
    constexpr float humanSpeed{2};

    auto robot = std::make_unique<Robot>(Robot{portee, tempsArret});

    auto rail1 = std::make_unique<Rail>(Rail{railPos1, railPos2, std::move(robot)});
    auto rail2 = std::make_unique<Rail>(Rail{railPos1, railPos2, std::move(robot)});

    auto human1 = std::make_unique<Human>(Human{humanPos1, humanSpeed});

    app.addRail(std::move(rail1));
    app.addHuman(std::move(human1));

    // app.addRail(std::move(rail2));  // todo : ajouter un deuxieme rail fait planter le programme, pourquoi?

    auto human2 = std::make_unique<Human>(Human{humanPos2, humanSpeed});
    app.addHuman(std::move(human2));

    app();

    return 0;
}
