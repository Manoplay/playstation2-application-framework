cmake_minimum_required(VERSION 3.23)

project(
    paf
    VERSION 0.1.0
    DESCRIPTION "PlayStation 2 Application Framework"
    LANGUAGES C CXX
)

if(NOT PS2)
    message(FATAL_ERROR
        "This project targets PlayStation 2 (EE). "
        "Configure with the PS2DEV toolchain file, e.g.:\n"
        "  cmake --preset ps2-release"
    )
endif()

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(PAF_BUILD_SAMPLES "Build sample applications" ${PROJECT_IS_TOP_LEVEL})
option(PAF_INSTALL "Generate install and export targets" ${PROJECT_IS_TOP_LEVEL})
option(PAF_ENABLE_WARNINGS "Enable strict compiler warnings for PAF" ON)

add_subdirectory(src/framework)

if(PAF_BUILD_SAMPLES)
    add_subdirectory(src/samples)
endif()
