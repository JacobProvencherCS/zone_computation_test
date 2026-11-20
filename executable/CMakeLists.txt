
# EXECUTABLES ===============================================================
set(
        EXECUTABLES
        tmp1
        tmp2
        main_exe
)

foreach (exe IN LISTS EXECUTABLES)
    add_executable(
            ${exe}
            src/${exe}.cpp
    )
    target_link_libraries(${exe} PRIVATE application_lib)
endforeach ()

