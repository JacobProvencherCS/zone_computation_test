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

// Check if a line segment overlaps with a circle and return interval [t1, t2] along the line segment [0, 1]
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

int main() {
    const int screenWidth = 900;
    const int screenHeight = 700;

    InitWindow(screenWidth, screenHeight, "Raylib - Concentric Security Zones");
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
            // Check Line Handles First
            if (CheckCollisionPointCircle(mousePos, p1.pos, p1.radius)) {
                p1.isDragging = true;
            } else if (CheckCollisionPointCircle(mousePos, p2.pos, p2.radius)) {
                p2.isDragging = true;
            }
            // Check Circle Nodes (Buffer boundary area)
            else if (CheckCollisionPointCircle(mousePos, c1.center, c1.bufferRadius)) {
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

        // --- Overlap Checks ---
        bool bufferOverlap = CheckCollisionCircles(c1.center, c1.bufferRadius, c2.center, c2.bufferRadius);
        bool criticalOverlap = CheckCollisionCircles(c1.center, c1.criticalRadius, c2.center, c2.criticalRadius);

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

        // 1. Draw Outer Buffer Zone Outlines (Always Gold/Yellow)
        DrawCircleLinesV(c1.center, c1.bufferRadius, GOLD);
        DrawCircleLinesV(c2.center, c2.bufferRadius, GOLD);

        // 2. Draw Inner Critical Zone Outlines (Always Red)
        DrawCircleLinesV(c1.center, c1.criticalRadius, RED);
        DrawCircleLinesV(c2.center, c2.criticalRadius, RED);

        // 3. Draw Center Points
        DrawCircleV(c1.center, 3.0f, DARKGRAY);
        DrawCircleV(c2.center, 3.0f, DARKGRAY);

        // 4. Base Line
        DrawLineEx(p1.pos, p2.pos, 3.0f, LIGHTGRAY);

        // 5. Line Highlight: Security Buffer Zone (Always Gold Line)
        if (hit1_buf) {
            DrawLineEx(Vector2Lerp(p1.pos, p2.pos, t1_buf_a), Vector2Lerp(p1.pos, p2.pos, t1_buf_b), 6.0f, GOLD);
        }
        if (hit2_buf) {
            DrawLineEx(Vector2Lerp(p1.pos, p2.pos, t2_buf_a), Vector2Lerp(p1.pos, p2.pos, t2_buf_b), 6.0f, GOLD);
        }

        // Buffer Zone Union Highlight along the line (Kept Gold)
        if (hit1_buf && hit2_buf && (std::max(t1_buf_a, t2_buf_a) <= std::min(t1_buf_b, t2_buf_b))) {
            float minT = std::min(t1_buf_a, t2_buf_a);
            float maxT = std::max(t1_buf_b, t2_buf_b);
            DrawLineEx(Vector2Lerp(p1.pos, p2.pos, minT), Vector2Lerp(p1.pos, p2.pos, maxT), 6.0f, GOLD);
        }

        // 6. Line Highlight: Critical Zone (Always Red Line)
        if (hit1_crit) {
            DrawLineEx(Vector2Lerp(p1.pos, p2.pos, t1_crit_a), Vector2Lerp(p1.pos, p2.pos, t1_crit_b), 9.0f, RED);
        }
        if (hit2_crit) {
            DrawLineEx(Vector2Lerp(p1.pos, p2.pos, t2_crit_a), Vector2Lerp(p1.pos, p2.pos, t2_crit_b), 9.0f, RED);
        }

        // Critical Zone Union Highlight along the line (Kept Red)
        if (hit1_crit && hit2_crit && (std::max(t1_crit_a, t2_crit_a) <= std::min(t1_crit_b, t2_crit_b))) {
            float minT = std::min(t1_crit_a, t2_crit_a);
            float maxT = std::max(t1_crit_b, t2_crit_b);
            DrawLineEx(Vector2Lerp(p1.pos, p2.pos, minT), Vector2Lerp(p1.pos, p2.pos, maxT), 9.0f, RED);
        }

        // 7. Line Endpoint Handles
        DrawCircleV(p1.pos, p1.radius, p1.isDragging ? YELLOW : WHITE);
        DrawCircleLinesV(p1.pos, p1.radius, DARKGRAY);

        DrawCircleV(p2.pos, p2.radius, p2.isDragging ? YELLOW : WHITE);
        DrawCircleLinesV(p2.pos, p2.radius, DARKGRAY);

        // UI / Info
        DrawText("CRITICAL ZONE (Red Circle Outline)", 20, 20, 16, RED);
        DrawText("SECURITY BUFFER ZONE (Yellow Circle Outline)", 20, 42, 16, GOLD);
        if (criticalOverlap) {
            DrawText("Status: CRITICAL ZONES OVERLAPPING", 20, 68, 16, RED);
        } else if (bufferOverlap) {
            DrawText("Status: BUFFER ZONES OVERLAPPING", 20, 68, 16, GOLD);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}