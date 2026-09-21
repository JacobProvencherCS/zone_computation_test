
# EXECUTABLES ===============================================================
set(
        EXECUTABLES
        testing_executable
        main_executable
)

foreach (exe IN LISTS EXECUTABLES)
    add_executable(${exe} src/${exe}.cpp)
    target_link_libraries(${exe} PRIVATE application_lib)
endforeach ()

