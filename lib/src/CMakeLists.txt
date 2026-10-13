
# CUSTOM LIBRARY ==========================================================================
set(
        APPLICATION_SOURCES
        Application.cpp
        Point.cpp
        Human.cpp
        Entity.cpp
        RobotSurRail.cpp
        Utils.cpp
        ZoneSecurite.cpp
)
add_library(application_lib STATIC ${APPLICATION_SOURCES})
target_include_directories(application_lib PUBLIC ${PROJECT_SOURCE_DIR}/lib/include)
target_link_libraries(application_lib PUBLIC raylib Eigen3::Eigen)
