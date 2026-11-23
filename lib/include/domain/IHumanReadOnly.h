/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#ifndef ZONE_COMPUTATION_TEST_IHUMANREADONLY_H
#define ZONE_COMPUTATION_TEST_IHUMANREADONLY_H

#include "IEntityReadOnly.h"

namespace Collarobotion
{
    /**
     * @class IHumanReadOnly
     * @brief Interface pour pouvoir passer un objet <code>Human</code> en <i>read-only</i>.
     */
    class IHumanReadOnly : public virtual IEntityReadOnly {};
}

#endif //ZONE_COMPUTATION_TEST_IHUMANREADONLY_H
