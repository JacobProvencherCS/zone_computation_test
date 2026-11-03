#include "Renderer.h"

namespace Collarobotion
{
    Renderer::Renderer() = default;

    void Renderer::drawEntities(const std::vector<std::unique_ptr<IEntityReadOnly> > &p_entities) const
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        for (const auto &entityReadOnly: p_entities)
            entityReadOnly->accept(m_drawerVisitor);

        EndDrawing();
    }
}
