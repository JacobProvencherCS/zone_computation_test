
# CUSTOM LIBRARY ==========================================================================
set(
        APPLICATION_SOURCES
        Application.cpp
        ../include/Rail.h
        ../include/Human.h
)
add_library(application_lib STATIC ${APPLICATION_SOURCES})
target_include_directories(application_lib PUBLIC ${PROJECT_SOURCE_DIR}/lib/include)
target_link_libraries(application_lib PUBLIC raylib)
