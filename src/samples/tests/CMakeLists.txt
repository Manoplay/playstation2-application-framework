add_executable(tests tests.cpp)

set_target_properties(tests PROPERTIES SUFFIX ".elf")

target_link_libraries(tests PRIVATE paf::paf)

add_custom_command(TARGET tests POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "$ENV{PS2SDK}/iop/irx/poweroff.irx"
        "$<TARGET_FILE_DIR:tests>/poweroff.irx"
    COMMENT "Copying poweroff.irx"
)
