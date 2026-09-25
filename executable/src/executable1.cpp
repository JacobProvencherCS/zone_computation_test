#include "Application.h"


int main()
{
    Collarobotion::Application app(900, 700);

    constexpr Point railPos1{0, 3};
    constexpr Point railPos2{5, 2};
    constexpr Point humanPos{2.5f, 2.5f};
    constexpr float portee{1.0f};
    constexpr float tempsArret{1.0f};
    constexpr float humanSpeed{2};
    constexpr float facteurMultiplicatif{2.0f};

    auto robot = std::make_unique<Robot>(Robot{portee, tempsArret});
    auto rail = std::make_unique<Rail>(Rail{railPos1, railPos2, std::move(robot)});
    auto human = std::make_unique<Human>(Human{humanPos, humanSpeed});

    app.addRail(std::move(rail));
    app.addHuman(std::move(human));

    app();

    return 0;
}
