# Pcsx2.cmake
#
# Locates PCSX2 on the host and provides helper targets to launch or debug
# PlayStation 2 ELF executables with PCSX2's integrated debugger.

find_program(PCSX2_EXECUTABLE
    NAMES pcsx2-qt pcsx2 PCSX2
    HINTS
        "/Applications/PCSX2.app/Contents/MacOS"
        "$ENV{HOME}/Applications/PCSX2.app/Contents/MacOS"
    DOC "Path to the PCSX2 emulator executable"
)

option(PAF_PCSX2_FASTBOOT "Pass -fastboot when launching PCSX2" ON)

if(PCSX2_EXECUTABLE)
    set(PAF_PCSX2_BASE_ARGS "")
    if(PAF_PCSX2_FASTBOOT)
        list(APPEND PAF_PCSX2_BASE_ARGS "-fastboot")
    endif()
    list(APPEND PAF_PCSX2_BASE_ARGS "-elf")

    if(NOT DEFINED CMAKE_CROSSCOMPILING_EMULATOR)
        set(CMAKE_CROSSCOMPILING_EMULATOR "${PCSX2_EXECUTABLE}" ${PAF_PCSX2_BASE_ARGS})
    endif()
endif()

function(paf_add_pcsx2_targets target)
    if(NOT PCSX2_EXECUTABLE)
        return()
    endif()

    if(NOT TARGET "${target}")
        message(FATAL_ERROR "paf_add_pcsx2_targets: '${target}' is not a valid target.")
    endif()

    add_custom_target("run_${target}"
        COMMAND "${PCSX2_EXECUTABLE}" ${PAF_PCSX2_BASE_ARGS} "$<TARGET_FILE:${target}>"
        DEPENDS "${target}"
        WORKING_DIRECTORY "$<TARGET_FILE_DIR:${target}>"
        USES_TERMINAL
        COMMENT "Running ${target} in PCSX2"
    )

    add_custom_target("debug_${target}"
        COMMAND "${PCSX2_EXECUTABLE}" ${PAF_PCSX2_BASE_ARGS} "$<TARGET_FILE:${target}>" "-debugger"
        DEPENDS "${target}"
        WORKING_DIRECTORY "$<TARGET_FILE_DIR:${target}>"
        USES_TERMINAL
        COMMENT "Debugging ${target} in PCSX2"
    )
endfunction()
