#include <memory>
#include "Application.h"
#include "Human.h"
#include "Rail.h"

int main()
{
    const Collarobotion::Application app(900, 700);

    constexpr std::vector<std::unique_ptr<Human>> humans;
    constexpr std::vector<std::unique_ptr<Rail>> rails;

    app.showResults(humans, rails);

    return 0;
}