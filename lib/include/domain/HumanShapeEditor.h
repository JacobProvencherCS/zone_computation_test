/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#ifndef ZONE_COMPUTATION_TEST_HUMANSHAPEEDITOR_H
#define ZONE_COMPUTATION_TEST_HUMANSHAPEEDITOR_H

#include "domain/IShapeEditor.h"
#include "Human.h"

namespace Collarobotion
{
    /**
     * @class HumanShapeEditor
     * @brief Class that allows the extraction for any operations made on Human type objects.
     */
    class HumanShapeEditor : public IShapeEditor
    {
    public:
        explicit HumanShapeEditor(Human &p_human);
        bool tryGrabShape(const Point &p_pointer) override;
        void grab(const Point &p_pointer) override;

    private:
        Human &m_human;
    };
}


#endif //ZONE_COMPUTATION_TEST_HUMANSHAPEEDITOR_H
