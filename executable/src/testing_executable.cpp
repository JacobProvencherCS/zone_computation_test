#include <raylib.h>
#include <cmath>
#include <vector>
#include <memory>

struct Point
{
    float x;
    float y;
};

struct Robot
{
    float portee;
    float tempsArret;
};

struct Rail
{
    Point p1;
    Point p2;
    std::unique_ptr<Robot> robot;
};

struct Human
{
    Point pos; // est-ce que je pourrais mettre `Point p1` ici?
    float speed;
};

std::vector<std::pair<float, float> > getZoneInterval(const std::unique_ptr<Rail> &p_rail,
                                                      const std::unique_ptr<Human> &p_human,
                                                      const bool unBool)
{
    std::vector<std::pair<float, float> > result;

    const Point c{p_human->pos.x, p_human->pos.y};
    const Point p1{p_rail->p1.x, p_rail->p1.y};
    const Point p2{p_rail->p2.x, p_rail->p2.y};
    const float r = p_human->speed * p_rail->robot->tempsArret + p_rail->robot->portee * unBool;

    const float Dx = p2.x - p1.x;
    const float Dy = p2.y - p1.y;
    const float Fx = p1.x - c.x;
    const float Fy = p1.y - c.y;

    const float A = Dx * Dx + Dy * Dy;
    const float B = 2 * (Fx * Dx + Fy * Dy);
    const float C = Fx * Fx + Fy * Fy - r * r;

    const float disc = B * B - 4 * A * C;

    if (disc < 0) return result;

    const float sq = std::sqrt(disc);
    const float t1 = (-B + sq) / (2 * A);
    const float t2 = (-B - sq) / (2 * A);

    for (const float t: {t1, t2})
    {
        if (t >= 0 && t <= 1)
        {
            float x = Dx * t + p1.x;
            float y = Dy * t + p1.y;
            result.emplace_back(x, y);
        }
    }
    return result;
}

// Convertit une coordonnee "monde" en coordonnee ecran.
Vector2 WorldToScreen(const float wx, const float wy, const float scale, const float offsetX, const float offsetY)
{
    return {offsetX + wx * scale, offsetY - wy * scale};
}

// Inverse de WorldToScreen : convertit une position ecran (souris) en coordonnee monde.
Vector2 ScreenToWorld(const float sx, const float sy, const float scale, const float offsetX, const float offsetY)
{
    return {(sx - offsetX) / scale, (offsetY - sy) / scale};
}

enum class DragTarget
{
    None,
    HumanPos,
    RailP1,
    RailP2
};

void showResults(const std::unique_ptr<Human> &human,
                 const std::unique_ptr<Rail> &rail,
                 const int screenWidth,
                 const int screenHeight)
{
    // Echelle et decalage pour centrer le dessin a l'ecran
    constexpr float scale = 80.0f;
    const float offsetX = screenWidth / 2.0f - 150.0f;
    const float offsetY = screenHeight / 2.0f + 50.0f;
    constexpr float grabRadius = 12.0f;
    const float facteurMutliplicatif{2.0f};

    auto dragging = DragTarget::None;

    while (!WindowShouldClose())
    {
        const Vector2 mouse = GetMousePosition();

        // Positions ecran actuelles (avant deplacement eventuel), utilisees pour detecter un clic
        Vector2 p1ToScreen = WorldToScreen(rail->p1.x, rail->p1.y, scale, offsetX, offsetY);
        Vector2 p2ToScreen = WorldToScreen(rail->p2.x, rail->p2.y, scale, offsetX, offsetY);
        Vector2 humanPosToScreen = WorldToScreen(human->pos.x, human->pos.y, scale, offsetX, offsetY);

        // check if any object is selected
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            if (CheckCollisionPointCircle(mouse, humanPosToScreen, grabRadius))
                dragging = DragTarget::HumanPos;
            else if (CheckCollisionPointCircle(mouse, p1ToScreen, grabRadius))
                dragging = DragTarget::RailP1;
            else if (CheckCollisionPointCircle(mouse, p2ToScreen, grabRadius))
                dragging = DragTarget::RailP2;
        }

        // check if object is released
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
        {
            dragging = DragTarget::None;
        }

        // move object according to mouse position
        if (dragging != DragTarget::None)
        {
            const auto [x, y] = ScreenToWorld(mouse.x, mouse.y, scale, offsetX, offsetY);
            switch (dragging)
            {
                case DragTarget::HumanPos:
                    human->pos.x = x;
                    human->pos.y = y;
                    break;
                case DragTarget::RailP1:
                    rail->p1.x = x;
                    rail->p1.y = y;
                    break;
                case DragTarget::RailP2:
                    rail->p2.x = x;
                    rail->p2.y = y;
                    break;
                default:
                    break;
            }

            // Recalcule les positions ecran avec les nouvelles coordonnees pour un rendu sans decalage
            p1ToScreen = WorldToScreen(rail->p1.x, rail->p1.y, scale, offsetX, offsetY);
            p2ToScreen = WorldToScreen(rail->p2.x, rail->p2.y, scale, offsetX, offsetY);
            humanPosToScreen = WorldToScreen(human->pos.x, human->pos.y, scale, offsetX, offsetY);
        }

        // Zone de danger et intersections recalculees a chaque frame (les points peuvent bouger)
        const float rTotal = human->speed * rail->robot->tempsArret + rail->robot->portee;
        const float rHuman = human->speed * rail->robot->tempsArret;
        const auto redIntersectionPoints = getZoneInterval(rail, human, true);

        auto robotJauneFrame = std::make_unique<Robot>(Robot{
            rail->robot->portee,
            rail->robot->tempsArret * facteurMutliplicatif
        });
        auto railJaune = std::make_unique<Rail>(Rail{rail->p1, rail->p2, std::move(robotJauneFrame)});
        const auto yellowIntersectionPoints = getZoneInterval(railJaune, human, false);

        BeginDrawing();
        ClearBackground(RAYWHITE);

        // Segment du robot (p1 -> p2)
        const Color p1Color = dragging == DragTarget::RailP1 ? ORANGE : BLUE;
        const Color p2Color = dragging == DragTarget::RailP2 ? ORANGE : BLUE;
        DrawLineEx(p1ToScreen, p2ToScreen, 4.0f, DARKBLUE);
        DrawCircleV(p1ToScreen, 6, p1Color);
        DrawCircleV(p2ToScreen, 6, p2Color);
        DrawText("p1", static_cast<int>(p1ToScreen.x) + 10, static_cast<int>(p1ToScreen.y) - 10, 18, BLUE);
        DrawText("p2", static_cast<int>(p2ToScreen.x) + 10, static_cast<int>(p2ToScreen.y) - 10, 18, BLUE);

        // Cercle de danger autour de l'humain
        const Color humanColor = dragging == DragTarget::HumanPos ? ORANGE : MAROON;
        DrawCircleLines(static_cast<int>(humanPosToScreen.x), static_cast<int>(humanPosToScreen.y), rTotal * scale,
                        BLUE);
        DrawCircleLines(static_cast<int>(humanPosToScreen.x), static_cast<int>(humanPosToScreen.y), rHuman * scale,
                        RED);
        DrawCircleLines(static_cast<int>(humanPosToScreen.x), static_cast<int>(humanPosToScreen.y),
                        rHuman * scale * facteurMutliplicatif,
                        ORANGE);
        DrawCircleV(humanPosToScreen, 6, humanColor);
        DrawText("humain", static_cast<int>(humanPosToScreen.x) + 10, static_cast<int>(humanPosToScreen.y) - 10, 18,
                 MAROON);

        // Points d'intersection
        for (const auto &[fst, snd]: redIntersectionPoints)
        {
            const Vector2 sPt = WorldToScreen(fst, snd, scale, offsetX, offsetY);
            DrawCircleV(sPt, 7, RED);
            DrawCircleLines(static_cast<int>(sPt.x), static_cast<int>(sPt.y), rail->robot->portee * scale, RED);
            DrawText(TextFormat("(%.2f, %.2f)", fst, snd),
                     static_cast<int>(sPt.x) + 10, static_cast<int>(sPt.y) + 10, 16, MAROON);
        }

        for (const auto &[fst, snd]: yellowIntersectionPoints)
        {
            const Vector2 sPt = WorldToScreen(fst, snd, scale, offsetX, offsetY);
            DrawCircleV(sPt, 7, YELLOW);
            // DrawCircleLines(static_cast<int>(sPt.x), static_cast<int>(sPt.y), rail->robot->portee * scale, YELLOW);
            DrawText(TextFormat("(%.2f, %.2f)", fst, snd),
                     static_cast<int>(sPt.x) + 10, static_cast<int>(sPt.y) + 10, 16, BLACK);
        }

        DrawText(TextFormat("Rayon de danger r = %.2f", rTotal), 20, 20, 20, BLACK);

        EndDrawing();
    }
    CloseWindow();
}

int main()
{
    constexpr int screenWidth = 900;
    constexpr int screenHeight = 700;

    InitWindow(screenWidth, screenHeight, "Zone de danger - segment robot / cercle humain");
    SetTargetFPS(60);

    // Donnees
    constexpr Point railPos1{0, 3};
    constexpr Point railPos2{5, 2};
    constexpr Point humanPos{2.5f, 2.5f};
    constexpr float portee{1.0f};
    constexpr float tempsArret{1.0f};
    constexpr float humanSpeed{2};
    constexpr float facteur{5.9};

    auto robotRouge = std::make_unique<Robot>(Robot{portee, tempsArret});
    auto robotJaune = std::make_unique<Robot>(Robot{portee, tempsArret * facteur});

    const auto rail = std::make_unique<Rail>(Rail{railPos1, railPos2, std::move(robotRouge)});
    const auto human = std::make_unique<Human>(Human{humanPos, humanSpeed});

    showResults(human, rail, screenWidth, screenHeight);

    return 0;
}
