#include <memory>

#include "domain/Application.h"
#include "domain/RobotSurRail.h"
#include "domain/Human.h"
#include "domain/Utils.h"


int main()
{
    Collarobotion::Application app(Collarobotion::k_screenwidth, Collarobotion::k_screenheight);

    Collarobotion::Point railPos1{12, 6};
    Collarobotion::Point railPos2{10, 5};

    Collarobotion::Point humanPos1{9, 7};
    Collarobotion::Point humanPos2{8, 4};

    auto rail1 = std::make_unique<Collarobotion::RobotSurRail>(railPos1);
    auto rail2 = std::make_unique<Collarobotion::RobotSurRail>(railPos2);

    auto human1 = std::make_unique<Collarobotion::Human>(humanPos1);
    auto human2 = std::make_unique<Collarobotion::Human>(humanPos2);

    app.addEntity(railPos1, 1, Collarobotion::EntityType::RobotSurRail);
    app.addEntity(humanPos1, 2, Collarobotion::EntityType::Human);

    app.addEntity(railPos2, 3, Collarobotion::EntityType::RobotSurRail);
    app.addEntity(humanPos2, 4, Collarobotion::EntityType::Human);

    app();

    return 0;
}
