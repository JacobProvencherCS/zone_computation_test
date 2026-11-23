/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#ifndef ZONE_COMPUTATION_TEST_ROBOTSURRAILSHAPEEDITOR_H
#define ZONE_COMPUTATION_TEST_ROBOTSURRAILSHAPEEDITOR_H

#include "domain/IShapeEditor.h"
#include "domain/RobotSurRail.h"

namespace Collarobotion
{
    /**
     * @class RobotSurRailShapeEditor
     * @brief Classe qui contient toute logique de mise à jour des attributs d'un RobotSurRail en fonction de PointerState
     */
    class RobotSurRailShapeEditor : public IShapeEditor
    {
    public:
        explicit RobotSurRailShapeEditor(RobotSurRail &p_robot);
        bool tryGrabShape(const Point &p_pointer) override;
        void grab(const Point &p_pointer) override;

    private:
        RobotSurRail &m_robot;
    };
}


#endif //ZONE_COMPUTATION_TEST_ROBOTSURRAILSHAPEEDITOR_H
