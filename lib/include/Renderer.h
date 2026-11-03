#ifndef ZONE_COMPUTATION_TEST_RENDERER_H
#define ZONE_COMPUTATION_TEST_RENDERER_H


#include <vector>
#include <memory>

#include "Entity.h"
#include "EntityDrawerVisitor.h"

namespace Collarobotion
{
    class Renderer
    {
    public:
        Renderer();
        void drawEntities(const std::vector<std::unique_ptr<IEntityReadOnly> > &p_entities) const;

    private:
        EntityDrawerVisitor m_drawerVisitor;
    };
}


#endif //ZONE_COMPUTATION_TEST_RENDERER_H
