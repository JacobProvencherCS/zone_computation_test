/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#ifndef ZONE_COMPUTATION_TEST_RENDERER_H
#define ZONE_COMPUTATION_TEST_RENDERER_H


#include <vector>

#include "domain/Entity.h"
#include "EntityDrawerVisitor.h"

namespace Collarobotion
{
    /**
     * @class Renderer
     * @brief L'equivalent d'un controleur sur l'orchestration de l'affichage des <code>Entity</code>
     */
    class Renderer
    {
    public:
        Renderer();
        void drawEntities(const std::vector<const IEntityReadOnly *> &p_entities) const;

    private:
        EntityDrawerVisitor m_drawerVisitor;
    };
}


#endif //ZONE_COMPUTATION_TEST_RENDERER_H
