
# CUSTOM LIBRARY ==========================================================================
set(
        APPLICATION_SOURCES

        domain/EntityFactory.cpp

        domain/Point.cpp
        domain/Human.cpp
        domain/Entity.cpp
        domain/RobotSurRail.cpp
        domain/ZoneSecurite.cpp

        domain/Utils.cpp

        domain/Application.cpp
        domain/Scene.cpp
        domain/Controller.cpp
        domain/InteractionHandler.cpp

        domain/IdleState.cpp
        domain/MovingEntityState.cpp
        domain/EditingEntityShapeState.cpp

        domain/ShapeEditorVisitor.cpp
        domain/RobotSurRailShapeEditor.cpp

        view/EntityDrawerVisitor.cpp
        view/MainWindow.cpp
        view/Renderer.cpp
        ../include/domain/IHumanReadOnly.h
        ../include/domain/IRobotSurRailReadOnly.h
        ../include/domain/IEntityEditorVisitor.h
)

add_library(application_lib STATIC ${APPLICATION_SOURCES})
target_include_directories(application_lib PUBLIC ${PROJECT_SOURCE_DIR}/lib/include)
target_link_libraries(application_lib PUBLIC raylib)
