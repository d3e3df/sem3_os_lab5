cmake_minimum_required(VERSION 3.10)
project(Lab5_DynamicLibs C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_library(dynamic_lib SHARED lib.c)
target_link_libraries(dynamic_lib m)

add_executable(prog1 prog1.c)
target_link_libraries(prog1 dynamic_lib m)

set_target_properties(prog1 PROPERTIES
    BUILD_RPATH "$ORIGIN"
    INSTALL_RPATH "$ORIGIN"
)

add_executable(prog2 prog2.c)
target_link_libraries(prog2 dl)
