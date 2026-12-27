add_executable(random_demo main.cpp)

set_target_properties(random_demo PROPERTIES SUFFIX ".elf")

target_link_libraries(random_demo PRIVATE paf::paf)

add_custom_command(TARGET random_demo POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/res"
        "$<TARGET_FILE_DIR:random_demo>/res"
    COMMENT "Copying random_demo resources"
)
