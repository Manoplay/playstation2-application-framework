include(Pcsx2)

add_subdirectory(dvdscreensaver)
add_subdirectory(random_demo)
add_subdirectory(tests)

paf_add_pcsx2_targets(dvdscreensaver)
paf_add_pcsx2_targets(random_demo)
paf_add_pcsx2_targets(tests)
