#include <memory>
#include <raylib.h>

#include "Application.h"
#include "Human.h"
#include "Rail.h"

int main()
{
    /*
    const Collarobotion::Application app(900, 700);

    constexpr std::vector<std::unique_ptr<Human>> humans;
    constexpr std::vector<std::unique_ptr<Rail>> rails;

    app.showResults(humans, rails);
    */

    constexpr int screenWidth = 900;
    constexpr int screenHeight = 700;

    InitWindow(screenWidth, screenHeight, "Test ligne");
    SetTargetFPS(60);

    // Ligne avec portion du milieu d'une couleur differente
    constexpr Vector2 start = {100, 300};
    constexpr Vector2 end   = {700, 300};

    constexpr float midStartT = 0.35f; // debut de la portion du milieu (0-1)
    constexpr float midEndT   = 0.65f; // fin de la portion du milieu (0-1)

    constexpr Vector2 midStart = {
        start.x + (end.x - start.x) * midStartT,
        start.y + (end.y - start.y) * midStartT
    };
    constexpr Vector2 midEnd = {
        start.x + (end.x - start.x) * midEndT,
        start.y + (end.y - start.y) * midEndT
    };

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawLineEx(start, midStart, 4.0f, BLUE); // portion gauche
        DrawLineEx(midStart, midEnd, 4.0f, GREEN); // portion du milieu
        DrawLineEx(midEnd, end, 4.0f, BLUE);     // portion droite

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
