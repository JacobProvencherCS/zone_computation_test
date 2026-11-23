/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#include "view/Renderer.h"

namespace Collarobotion
{
    Renderer::Renderer() = default;

    void Renderer::drawEntities(const std::vector<const IEntityReadOnly *> &p_entities) const
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        for (const auto &entityReadOnly: p_entities)
            entityReadOnly->accept(m_drawerVisitor);

        EndDrawing();
    }
}
