#include <raylib.h>
#include <cmath>
#include <algorithm>

// Retourne les parametres t (sur [0,1]) ou le segment start->end croise le cercle.
// Si aucune intersection, renvoie {-1, -1}.
static void GetLineCircleClip(Vector2 start, Vector2 end, Vector2 center, float radius,
                              float &tEnter, float &tExit)
{
    const float dx = end.x - start.x;
    const float dy = end.y - start.y;
    const float fx = start.x - center.x;
    const float fy = start.y - center.y;

    const float a = dx * dx + dy * dy;
    const float b = 2 * (fx * dx + fy * dy);
    const float c = fx * fx + fy * fy - radius * radius;

    const float disc = b * b - 4 * a * c;

    if (disc < 0)
    {
        tEnter = -1;
        tExit = -1;
        return;
    }

    const float sq = std::sqrt(disc);
    float t1 = (-b - sq) / (2 * a);
    float t2 = (-b + sq) / (2 * a);

    // Coupe l'intervalle a la portion du segment reellement dedans le cercle
    tEnter = std::clamp(t1, 0.0f, 1.0f);
    tExit  = std::clamp(t2, 0.0f, 1.0f);

    // Si le cercle ne touche pas du tout le segment (les deux clamps tombent au meme bord)
    if (t2 < 0 || t1 > 1)
    {
        tEnter = -1;
        tExit = -1;
    }
}

static Vector2 Lerp(Vector2 a, Vector2 b, float t)
{
    return {a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t};
}

int main()
{
    constexpr int screenWidth = 900;
    constexpr int screenHeight = 700;

    InitWindow(screenWidth, screenHeight, "Ligne coloree selon le cercle");
    SetTargetFPS(60);

    const Vector2 lineStart = {100, 350};
    const Vector2 lineEnd   = {700, 350};

    Vector2 circleCenter = {300, 350};
    constexpr float circleRadius = 80.0f;
    constexpr float grabRadius = 15.0f;

    bool dragging = false;

    while (!WindowShouldClose())
    {
        const Vector2 mouse = GetMousePosition();

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
            CheckCollisionPointCircle(mouse, circleCenter, grabRadius))
        {
            dragging = true;
        }
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
        {
            dragging = false;
        }
        if (dragging)
        {
            circleCenter = mouse;
        }

        float tEnter, tExit;
        GetLineCircleClip(lineStart, lineEnd, circleCenter, circleRadius, tEnter, tExit);

        BeginDrawing();
        ClearBackground(RAYWHITE);

        if (tEnter < 0)
        {
            // Pas d'intersection : toute la ligne est de la meme couleur
            DrawLineEx(lineStart, lineEnd, 4.0f, BLUE);
        }
        else
        {
            const Vector2 enterPt = Lerp(lineStart, lineEnd, tEnter);
            const Vector2 exitPt  = Lerp(lineStart, lineEnd, tExit);

            DrawLineEx(lineStart, enterPt, 4.0f, BLUE);  // portion avant le cercle
            DrawLineEx(enterPt, exitPt, 4.0f, YELLOW);      // portion dans le cercle
            DrawLineEx(exitPt, lineEnd, 4.0f, BLUE);     // portion apres le cercle
        }

        DrawCircleLines(static_cast<int>(circleCenter.x), static_cast<int>(circleCenter.y),
                        circleRadius, dragging ? ORANGE : DARKGRAY);
        DrawCircleV(circleCenter, 5, dragging ? ORANGE : DARKGRAY);

        DrawText("Cliquez-glissez le cercle par son centre", 20, 20, 18, GRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}