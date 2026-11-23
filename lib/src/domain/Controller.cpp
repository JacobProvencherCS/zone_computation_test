/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#include "domain/Controller.h"

namespace Collarobotion
{
    /**
     * @brief Une description trop cool.
     * @param p_scene
     */
    Controller::Controller(Scene *p_scene) : m_scene(p_scene) {}

    /**
     * @brief Une description trop cool.
     */
    Controller::~Controller() = default;

    /**
     * @brief Une description trop cool.
     * @param p_pointer
     */
    void Controller::updateScene(const PointerState &p_pointer)
    {
        m_interactionHandler.update(p_pointer);
    }

    /**
     * @brief Une description trop cool.
     * @param p_position
     * @param p_entityId
     * @param p_type
     */
    void Controller::addEntityAt(const Point &p_position, std::uint32_t p_entityId, EntityType p_type) const
    {
        m_scene->addEntityAt(p_position, p_entityId, p_type);
    }

    /**
     * @brief Une description trop cool.
     * @param p_entityId
     */
    void Controller::removeEntity(std::uint32_t p_entityId) const
    {
        m_scene->removeEntity(p_entityId);
    }

    void Controller::selectEntity(std::uint32_t p_entityId) const {}
    void Controller::moveEntity(std::uint32_t p_entityId, const Point &p_to) const {}
    void Controller::editEntity(std::uint32_t p_entityId, const Point &p_to) const {}
}
