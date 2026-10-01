#include "raylib.h"
#include "raymath.h"
#include <algorithm>
#include <cmath>

struct SecurityNode {
    Vector2 center;
    float criticalRadius; // Inner Red Circle
    float bufferRadius;   // Outer Yellow Circle
    bool isDragging;
};

struct LineEndpoint {
    Vector2 pos;
    float radius;
    bool isDragging;
};

// Check if a line segment overlaps with a circle and return interval [t1, t2] along line segment [0, 1]
bool GetCircleSegmentIntersection(Vector2 lineStart, Vector2 lineEnd, Vector2 circleCenter, float radius, float& t1, float& t2) {
    Vector2 d = Vector2Subtract(lineEnd, lineStart);
    Vector2 f = Vector2Subtract(lineStart, circleCenter);

    float a = Vector2DotProduct(d, d);
    if (a < 0.00001f) return false;

    float b = 2.0f * Vector2DotProduct(f, d);
    float c = Vector2DotProduct(f, f) - radius * radius;

    float discriminant = b * b - 4.0f * a * c;
    if (discriminant < 0) return false;

    discriminant = sqrtf(discriminant);
    t1 = (-b - discriminant) / (2.0f * a);
    t2 = (-b + discriminant) / (2.0f * a);

    if (t2 < 0.0f || t1 > 1.0f) return false;

    t1 = std::clamp(t1, 0.0f, 1.0f);
    t2 = std::clamp(t2, 0.0f, 1.0f);

    return t1 < t2;
}

// Normalizes an angle into [0, 360) range
float NormalizeAngleDeg(float angle) {
    while (angle < 0.0f) angle += 360.0f;
    while (angle >= 360.0f) angle -= 360.0f;
    return angle;
}

// Renders the correct outer union boundary outline of two circles
void DrawCircleUnionOutline(Vector2 c1, float r1, Vector2 c2, float r2, Color color, float lineThickness = 2.0f) {
    float d = Vector2Distance(c1, c2);

    // Case 1: Separate circles -> Draw both full circle outlines
    if (d >= r1 + r2) {
        DrawCircleLinesV(c1, r1, color);
        DrawCircleLinesV(c2, r2, color);
        return;
    }

    // Case 2: One circle inside the other -> Draw only the larger circle
    if (d <= std::abs(r1 - r2)) {
        if (r1 >= r2) DrawCircleLinesV(c1, r1, color);
        else          DrawCircleLinesV(c2, r2, color);
        return;
    }

    // Case 3: Intersecting circles -> Calculate exact outer arc ranges
    float baseAngle = atan2f(c2.y - c1.y, c2.x - c1.x) * RAD2DEG;

    // Intersection half-angle for circle 1
    float alpha1 = acosf((r1 * r1 + d * d - r2 * r2) / (2.0f * r1 * d)) * RAD2DEG;
    float c1_startAngle = NormalizeAngleDeg(baseAngle + alpha1);
    float c1_endAngle   = NormalizeAngleDeg(baseAngle - alpha1 + 360.0f);

    // Intersection half-angle for circle 2
    float alpha2 = acosf((r2 * r2 + d * d - r1 * r1) / (2.0f * r2 * d)) * RAD2DEG;
    float c2_startAngle = NormalizeAngleDeg(baseAngle + 180.0f + alpha2);
    float c2_endAngle   = NormalizeAngleDeg(baseAngle + 180.0f - alpha2 + 360.0f);

    // Ensure startAngle < endAngle for continuous clockwise sweep in raylib
    if (c1_startAngle > c1_endAngle) c1_endAngle += 360.0f;
    if (c2_startAngle > c2_endAngle) c2_endAngle += 360.0f;

    // Draw the outer arcs using DrawRing
    DrawRing(c1, r1 - lineThickness, r1, c1_startAngle, c1_endAngle, 64, color);
    DrawRing(c2, r2 - lineThickness, r2, c2_startAngle, c2_endAngle, 64, color);
}

int main() {
    const int screenWidth = 900;
    const int screenHeight = 700;

    InitWindow(screenWidth, screenHeight, "Raylib - Fixed Union Boundary Visualization");
    SetTargetFPS(60);

    // Dynamic 2D Line Endpoints
    LineEndpoint p1 = { { 150.0f, 500.0f }, 12.0f, false };
    LineEndpoint p2 = { { 750.0f, 200.0f }, 12.0f, false };

    // Concentric Nodes: Critical (Inner) & Buffer (Outer)
    SecurityNode c1 = { { 300.0f, 400.0f }, 45.0f, 85.0f, false };
    SecurityNode c2 = { { 550.0f, 300.0f }, 55.0f, 95.0f, false };

    while (!WindowShouldClose()) {
        Vector2 mousePos = GetMousePosition();

        // --- Interaction Logic ---
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (CheckCollisionPointCircle(mousePos, p1.pos, p1.radius)) {
                p1.isDragging = true;
            } else if (CheckCollisionPointCircle(mousePos, p2.pos, p2.radius)) {
                p2.isDragging = true;
            } else if (CheckCollisionPointCircle(mousePos, c1.center, c1.bufferRadius)) {
                c1.isDragging = true;
            } else if (CheckCollisionPointCircle(mousePos, c2.center, c2.bufferRadius)) {
                c2.isDragging = true;
            }
        }

        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
            p1.isDragging = false;
            p2.isDragging = false;
            c1.isDragging = false;
            c2.isDragging = false;
        }

        if (p1.isDragging) p1.pos = mousePos;
        if (p2.isDragging) p2.pos = mousePos;
        if (c1.isDragging) c1.center = mousePos;
        if (c2.isDragging) c2.center = mousePos;

        // --- Line Intersections ---
        float t1_buf_a = 0, t1_buf_b = 0, t2_buf_a = 0, t2_buf_b = 0;
        bool hit1_buf = GetCircleSegmentIntersection(p1.pos, p2.pos, c1.center, c1.bufferRadius, t1_buf_a, t1_buf_b);
        bool hit2_buf = GetCircleSegmentIntersection(p1.pos, p2.pos, c2.center, c2.bufferRadius, t2_buf_a, t2_buf_b);

        float t1_crit_a = 0, t1_crit_b = 0, t2_crit_a = 0, t2_crit_b = 0;
        bool hit1_crit = GetCircleSegmentIntersection(p1.pos, p2.pos, c1.center, c1.criticalRadius, t1_crit_a, t1_crit_b);
        bool hit2_crit = GetCircleSegmentIntersection(p1.pos, p2.pos, c2.center, c2.criticalRadius, t2_crit_a, t2_crit_b);

        // --- Drawing ---
        BeginDrawing();
        ClearBackground(RAYWHITE);

        // 1. Draw Outer Buffer Zone Union Boundary (Yellow/Gold)
        DrawCircleUnionOutline(c1.center, c1.bufferRadius, c2.center, c2.bufferRadius, GOLD, 2.0f);

        // 2. Draw Inner Critical Zone Union Boundary (Red)
        DrawCircleUnionOutline(c1.center, c1.criticalRadius, c2.center, c2.criticalRadius, RED, 2.0f);

        // 3. Draw Center Points
        DrawCircleV(c1.center, 3.0f, DARKGRAY);
        DrawCircleV(c2.center, 3.0f, DARKGRAY);

        // 4. Base Line
        DrawLineEx(p1.pos, p2.pos, 3.0f, LIGHTGRAY);

        // 5. Line Highlight: Security Buffer Zone (Gold Line)
        if (hit1_buf) {
            DrawLineEx(Vector2Lerp(p1.pos, p2.pos, t1_buf_a), Vector2Lerp(p1.pos, p2.pos, t1_buf_b), 6.0f, GOLD);
        }
        if (hit2_buf) {
            DrawLineEx(Vector2Lerp(p1.pos, p2.pos, t2_buf_a), Vector2Lerp(p1.pos, p2.pos, t2_buf_b), 6.0f, GOLD);
        }

        // 6. Line Highlight: Critical Zone (Red Line)
        if (hit1_crit) {
            DrawLineEx(Vector2Lerp(p1.pos, p2.pos, t1_crit_a), Vector2Lerp(p1.pos, p2.pos, t1_crit_b), 9.0f, RED);
        }
        if (hit2_crit) {
            DrawLineEx(Vector2Lerp(p1.pos, p2.pos, t2_crit_a), Vector2Lerp(p1.pos, p2.pos, t2_crit_b), 9.0f, RED);
        }

        // 7. Line Endpoint Drag Handles
        DrawCircleV(p1.pos, p1.radius, p1.isDragging ? YELLOW : WHITE);
        DrawCircleLinesV(p1.pos, p1.radius, DARKGRAY);

        DrawCircleV(p2.pos, p2.radius, p2.isDragging ? YELLOW : WHITE);
        DrawCircleLinesV(p2.pos, p2.radius, DARKGRAY);

        // Legend
        DrawText("CRITICAL ZONE UNION OUTLINE (RED)", 20, 20, 16, RED);
        DrawText("SECURITY BUFFER ZONE UNION OUTLINE (GOLD)", 20, 42, 16, GOLD);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}