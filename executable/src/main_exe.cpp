#include "raylib.h"
#include <cmath>
#include <vector>
#include <memory>

// --- 1. INTERFACE COMMUNE ---
class InteractableElement {
public:
    virtual ~InteractableElement() = default;

    virtual void update() = 0;             // Gère la logique d'interaction et de déplacement
    virtual void draw() const = 0;         // Gère le rendu visuel
    virtual bool contains(Vector2 pos) const = 0; // Test de collision (clic)
};

// --- 2. POINT ISOLÉ DRAGGABLE ---
class DraggablePoint : public InteractableElement {
private:
    Vector2 position;
    float radius;
    bool isDragging = false;
    Vector2 offset = { 0, 0 };

public:
    DraggablePoint(Vector2 pos, float r = 10.0f) : position(pos), radius(r) {}

    bool contains(Vector2 pos) const override {
        return CheckCollisionPointCircle(pos, position, radius);
    }

    void update() override {
        Vector2 mousePos = GetMousePosition();

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && contains(mousePos)) {
            isDragging = true;
            offset = { position.x - mousePos.x, position.y - mousePos.y };
        }

        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
            isDragging = false;
        }

        if (isDragging && IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            position = { mousePos.x + offset.x, mousePos.y + offset.y };
        }
    }

    void draw() const override {
        DrawCircleV(position, radius, BLUE);
    }

    Vector2 getPosition() const { return position; }
};

// --- 3. LIGNE DRAGGABLE (AVEC ROTATION CENTRALE) ---
class DraggableLine : public InteractableElement {
private:
    Vector2 p1;
    Vector2 p2;
    float handleRadius;

    Vector2* activePoint = nullptr;
    Vector2* oppositePoint = nullptr;
    Vector2 initialCenter = { 0, 0 };

    Vector2 grabOffset = { 0, 0 };
    bool isMovingAll = false;

    Vector2 getCenter() const {
        return { (p1.x + p2.x) / 2.0f, (p1.y + p2.y) / 2.0f };
    }

public:
    DraggableLine(Vector2 startP1, Vector2 startP2, float radius = 10.0f)
        : p1(startP1), p2(startP2), handleRadius(radius) {}

    bool contains(Vector2 pos) const override {
        Vector2 center = getCenter();
        return CheckCollisionPointCircle(pos, p1, handleRadius) ||
               CheckCollisionPointCircle(pos, p2, handleRadius) ||
               CheckCollisionPointCircle(pos, center, handleRadius);
    }

    void update() override {
        Vector2 mousePos = GetMousePosition();

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Vector2 center = getCenter();

            if (CheckCollisionPointCircle(mousePos, p1, handleRadius)) {
                activePoint = &p1;
                oppositePoint = &p2;
                initialCenter = center;
            }
            else if (CheckCollisionPointCircle(mousePos, p2, handleRadius)) {
                activePoint = &p2;
                oppositePoint = &p1;
                initialCenter = center;
            }
            else if (CheckCollisionPointCircle(mousePos, center, handleRadius)) {
                isMovingAll = true;
                grabOffset = { center.x - mousePos.x, center.y - mousePos.y };
            }
        }

        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
            activePoint = nullptr;
            oppositePoint = nullptr;
            isMovingAll = false;
        }

        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            if (activePoint != nullptr && oppositePoint != nullptr) {
                // L'extrémité suit la souris, l'autre fait un miroir parfait (rotation centrale)
                *activePoint = mousePos;
                *oppositePoint = {
                    2.0f * initialCenter.x - mousePos.x,
                    2.0f * initialCenter.y - mousePos.y
                };
            }
            else if (isMovingAll) {
                // Translation globale
                Vector2 targetCenter = { mousePos.x + grabOffset.x, mousePos.y + grabOffset.y };
                Vector2 currentCenter = getCenter();
                Vector2 delta = { targetCenter.x - currentCenter.x, targetCenter.y - currentCenter.y };

                p1.x += delta.x; p1.y += delta.y;
                p2.x += delta.x; p2.y += delta.y;
            }
        }
    }

    void draw() const override {
        Vector2 center = getCenter();

        DrawLineEx(p1, p2, 4.0f, DARKBLUE);
        DrawCircleV(p1, handleRadius, RED);
        DrawCircleV(p2, handleRadius, RED);
        DrawCircleV(center, handleRadius, DARKGREEN);
    }
};

// --- 4. PROGRAMME PRINCIPAL ---
int main() {
    const int screenWidth = 800;
    const int screenHeight = 600;
    InitWindow(screenWidth, screenHeight, "Éditeur Géométrique POO - Raylib");

    // Une liste unique (polymorphisme) contenant des éléments de types différents
    std::vector<std::unique_ptr<InteractableElement>> scene;

    // Ajout de points isolés bleus
    scene.push_back(std::make_unique<DraggablePoint>(Vector2{150.0f, 150.0f}));
    scene.push_back(std::make_unique<DraggablePoint>(Vector2{650.0f, 450.0f}));

    // Ajout d'une ligne interactive
    scene.push_back(std::make_unique<DraggableLine>(Vector2{250.0f, 300.0f}, Vector2{550.0f, 300.0f}));

    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        // 1. Mise à jour polymorphe de tous les éléments de la scène
        for (auto& element : scene) {
            element->update();
        }

        // 2. Rendu graphique
        BeginDrawing();
        ClearBackground(RAYWHITE);

        // Dessin polymorphe de tous les éléments
        for (const auto& element : scene) {
            element->draw();
        }

        // Interface textuelle d'aide
        DrawText("Éditeur Géométrique POO (C++ / Raylib)", 20, 20, 20, DARKGRAY);
        DrawText("- Points BLEUS : Déplaçables librement", 20, 50, 16, GRAY);
        DrawText("- Ligne (Vert = Centre / Rouge = Extrémités) : Translation et Rotation centrale", 20, 75, 16, GRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}