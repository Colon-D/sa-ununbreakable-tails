cmake_minimum_required(VERSION 3.14)

project("SA-Ununbreakable-Tails")

add_library("${PROJECT_NAME}" SHARED
    "src/main.cpp"
)
target_compile_features("${PROJECT_NAME}" PRIVATE cxx_std_20)
set_target_properties("${PROJECT_NAME}" PROPERTIES CXX_EXTENSIONS OFF)

add_subdirectory(extern)
target_link_libraries("${PROJECT_NAME}" PUBLIC
    "mod_loader_common"
    "libmodutils"
)
