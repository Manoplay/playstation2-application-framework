add_executable(dvdscreensaver main.cpp)

set_target_properties(dvdscreensaver PROPERTIES SUFFIX ".elf")

target_link_libraries(dvdscreensaver PRIVATE paf::paf)

add_custom_command(TARGET dvdscreensaver POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/res"
        "$<TARGET_FILE_DIR:dvdscreensaver>/res"
    COMMENT "Copying dvdscreensaver resources"
)
