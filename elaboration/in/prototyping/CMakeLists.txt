

SET(CMAKE_AUTOMOC ON)
SET(CMAKE_AUTORCC ON)
SET(CMAKE_AUTOUIC ON)

SET(CMAKE_AUTOUIC_SEARCH_PATHS ${CMAKE_CURRENT_SOURCE_DIR}/ui)

FIND_PACKAGE(Qt6 REQUIRED COMPONENTS Widgets Core Gui)

QT_ADD_EXECUTABLE(
        gui

        src/MainWindow.cpp

        src/windowtest.cpp
        include/windowtest.h
        ui/windowtest.ui
)

TARGET_INCLUDE_DIRECTORIES(
        gui PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

TARGET_LINK_LIBRARIES(
        gui PRIVATE
        Qt6::Widgets
        Qt6::Core
        Qt6::Gui
)

IF (WIN32)
    GET_TARGET_PROPERTY(_qmake_executable Qt6::qmake IMPORTED_LOCATION)
    GET_FILENAME_COMPONENT(_qt_bin_dir "${_qmake_executable}" DIRECTORY)
    FIND_PROGRAM(WINDEPLOYQT_EXECUTABLE windeployqt HINTS "${_qt_bin_dir}")

    IF (WINDEPLOYQT_EXECUTABLE)
        ADD_CUSTOM_COMMAND(
                TARGET gui POST_BUILD
                COMMAND "${WINDEPLOYQT_EXECUTABLE}" --no-translations
                "$<TARGET_FILE:gui>"
        )
    ENDIF ()
ENDIF ()
