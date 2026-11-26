# EXECUTABLES ===============================================================
find_package(Qt6 REQUIRED COMPONENTS
             Core Gui 3DCore 3DRender 3DInput 3DExtras)

set(EXECUTABLES main_exe)

foreach (exe IN LISTS EXECUTABLES)
    add_executable(${exe} src/${exe}.cpp)
    target_link_libraries(${exe} PRIVATE application_lib)
endforeach ()

# Exécutable Qt 3D
add_executable(qt-test src/qt-test.cpp)
target_link_libraries(qt-test PRIVATE
                      Qt6::Core
                      Qt6::Gui
                      Qt6::3DCore
                      Qt6::3DRender
                      Qt6::3DInput
                      Qt6::3DExtras
                      application_lib
)
