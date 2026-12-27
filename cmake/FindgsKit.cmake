# FindgsKit.cmake
#
# Locates gsKit (libdmakit, libgskit, libgskit_toolkit) in a PS2DEV environment
# without relying on gsKit.pc, which may contain non-relocatable build paths.
#
# Imported targets:
#   gsKit::dmakit
#   gsKit::gskit
#   gsKit::toolkit
#
# Result variables:
#   gsKit_FOUND
#   gsKit_INCLUDE_DIRS
#   gsKit_LIBRARIES

include(FindPackageHandleStandardArgs)

find_path(gsKit_INCLUDE_DIR
    NAMES gsKit.h
    HINTS ENV GSKIT
    PATH_SUFFIXES include gsKit/include
)

find_library(gsKit_DMAKIT_LIBRARY
    NAMES dmakit
    HINTS ENV GSKIT
    PATH_SUFFIXES lib gsKit/lib
)

find_library(gsKit_GSKIT_LIBRARY
    NAMES gskit
    HINTS ENV GSKIT
    PATH_SUFFIXES lib gsKit/lib
)

find_library(gsKit_TOOLKIT_LIBRARY
    NAMES gskit_toolkit
    HINTS ENV GSKIT
    PATH_SUFFIXES lib gsKit/lib
)

find_package(ZLIB QUIET)
find_package(PNG QUIET)
find_package(JPEG QUIET)
# ps2sdk's TiffConfig.cmake references liblzma::liblzma without importing it.
find_package(liblzma CONFIG QUIET)
if(TARGET LibLZMA::LibLZMA)
    set(LibLZMA_FOUND TRUE)
else()
    find_package(LibLZMA QUIET)
endif()
find_package(TIFF QUIET)

find_package_handle_standard_args(gsKit
    REQUIRED_VARS
        gsKit_INCLUDE_DIR
        gsKit_DMAKIT_LIBRARY
        gsKit_GSKIT_LIBRARY
        gsKit_TOOLKIT_LIBRARY
        ZLIB_FOUND
        PNG_FOUND
        JPEG_FOUND
        TIFF_FOUND
        LibLZMA_FOUND
)

if(gsKit_FOUND)
    set(gsKit_INCLUDE_DIRS "${gsKit_INCLUDE_DIR}")
    set(gsKit_LIBRARIES
        "${gsKit_TOOLKIT_LIBRARY}"
        "${gsKit_GSKIT_LIBRARY}"
        "${gsKit_DMAKIT_LIBRARY}"
    )

    if(NOT TARGET gsKit::dmakit)
        add_library(gsKit::dmakit STATIC IMPORTED)
        set_target_properties(gsKit::dmakit PROPERTIES
            IMPORTED_LOCATION "${gsKit_DMAKIT_LIBRARY}"
            INTERFACE_INCLUDE_DIRECTORIES "${gsKit_INCLUDE_DIR}"
        )
    endif()

    if(NOT TARGET gsKit::gskit)
        add_library(gsKit::gskit STATIC IMPORTED)
        set_target_properties(gsKit::gskit PROPERTIES
            IMPORTED_LOCATION "${gsKit_GSKIT_LIBRARY}"
            INTERFACE_INCLUDE_DIRECTORIES "${gsKit_INCLUDE_DIR}"
            INTERFACE_LINK_LIBRARIES "gsKit::dmakit"
        )
    endif()

    if(NOT TARGET gsKit::toolkit)
        add_library(gsKit::toolkit STATIC IMPORTED)
        set_target_properties(gsKit::toolkit PROPERTIES
            IMPORTED_LOCATION "${gsKit_TOOLKIT_LIBRARY}"
            INTERFACE_INCLUDE_DIRECTORIES "${gsKit_INCLUDE_DIR}"
            INTERFACE_LINK_LIBRARIES
                "gsKit::gskit;TIFF::TIFF;JPEG::JPEG;PNG::PNG;LibLZMA::LibLZMA;ZLIB::ZLIB;m"
        )
    endif()
endif()

mark_as_advanced(
    gsKit_INCLUDE_DIR
    gsKit_DMAKIT_LIBRARY
    gsKit_GSKIT_LIBRARY
    gsKit_TOOLKIT_LIBRARY
)
