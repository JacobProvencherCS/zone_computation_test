/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#ifndef ZONE_COMPUTATION_TEST_IENTITY_H
#define ZONE_COMPUTATION_TEST_IENTITY_H


namespace Collarobotion
{
    class IEntityEditorVisitor;

    /**
     * @class IEntity
     * @brief Interface to allow modifying visitors on domain objects.
     * @note This interface is different than a <i>read-only</i> interface.
     */
    class IEntity
    {
    public:
        virtual ~IEntity() = default;
        virtual void accept(IEntityEditorVisitor &p_visitor) = 0;
    };
}


#endif //ZONE_COMPUTATION_TEST_IENTITY_H
