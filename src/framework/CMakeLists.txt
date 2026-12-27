find_package(gsKit REQUIRED)

add_library(paf STATIC)
add_library(paf::paf ALIAS paf)

target_sources(paf
    PRIVATE
        Console.cpp
        PAFInput.cpp
        PAFTimer.cpp
        Path.cpp
        ScreenManager.cpp
        Strings.cpp
        System.cpp
        Renderables/FontM.cpp
        Renderables/Screen.cpp
        Renderables/Square.cpp
        Renderables/Texture.cpp
        Screens/ErrorScreen.cpp
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}"
        FILES
            Closeable.h
            Console.h
            PAFInput.h
            PAFTimer.h
            Path.h
            ScreenManager.h
            Strings.h
            System.h
            Renderables/Color.h
            Renderables/FontM.h
            Renderables/Renderable.h
            Renderables/Screen.h
            Renderables/Square.h
            Renderables/Texture.h
            Screens/ErrorScreen.h
)

target_compile_features(paf PUBLIC cxx_std_17)

target_compile_options(paf
    PUBLIC
        -fno-exceptions
        -fno-rtti
    PRIVATE
        $<$<CONFIG:Release,RelWithDebInfo>:-funroll-loops;-fexpensive-optimizations>
)

if(PAF_ENABLE_WARNINGS)
    target_compile_options(paf
        PRIVATE
            -Wall
            -Wformat=2
            -Wmissing-braces
            -Wparentheses
            -Wpointer-arith
            -Wreturn-type
            -Wsequence-point
            -Wswitch
            -Wuninitialized
            -Wunknown-pragmas
            -Wwrite-strings
            -Wno-undef
    )
endif()

target_link_libraries(paf
    PUBLIC
        gsKit::toolkit
        gsKit::gskit
        gsKit::dmakit
        debug
        cdvd
        patches
        pad
        poweroff
)

if(PAF_INSTALL)
    set(_paf_cmake_install_dir "${CMAKE_INSTALL_LIBDIR}/cmake/paf")

    install(TARGETS paf
        EXPORT pafTargets
        ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
        FILE_SET HEADERS DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
    )

    install(EXPORT pafTargets
        FILE pafTargets.cmake
        NAMESPACE paf::
        DESTINATION "${_paf_cmake_install_dir}"
    )

    configure_package_config_file(
        "${PROJECT_SOURCE_DIR}/cmake/pafConfig.cmake.in"
        "${CMAKE_CURRENT_BINARY_DIR}/pafConfig.cmake"
        INSTALL_DESTINATION "${_paf_cmake_install_dir}"
    )

    write_basic_package_version_file(
        "${CMAKE_CURRENT_BINARY_DIR}/pafConfigVersion.cmake"
        VERSION "${PROJECT_VERSION}"
        COMPATIBILITY SameMajorVersion
    )

    install(
        FILES
            "${CMAKE_CURRENT_BINARY_DIR}/pafConfig.cmake"
            "${CMAKE_CURRENT_BINARY_DIR}/pafConfigVersion.cmake"
            "${PROJECT_SOURCE_DIR}/cmake/FindgsKit.cmake"
        DESTINATION "${_paf_cmake_install_dir}"
    )
endif()
