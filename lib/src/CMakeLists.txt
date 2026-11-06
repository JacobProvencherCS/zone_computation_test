
# CUSTOM LIBRARY ==========================================================================
set(
        APPLICATION_SOURCES

        domain/Scene.cpp
        domain/Point.cpp
        domain/Human.cpp
        domain/Entity.cpp
        domain/RobotSurRail.cpp
        domain/Utils.cpp
        domain/ZoneSecurite.cpp
        domain/Application.cpp
        
        view/EntityDrawerVisitor.cpp
        view/MainWindow.cpp
        view/Renderer.cpp
)

add_library(application_lib STATIC ${APPLICATION_SOURCES})
target_include_directories(application_lib PUBLIC ${PROJECT_SOURCE_DIR}/lib/include)
target_link_libraries(application_lib PUBLIC raylib)
