add_executable(device
    "${CMAKE_CURRENT_SOURCE_DIR}/features.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/properties.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/main.c"
)

target_include_directories(device PRIVATE ${CCB_VOLK_DIR})

target_compile_definitions(device PRIVATE VK_NO_PROTOTYPES)
target_link_libraries(device PRIVATE volk::volk_headers Vulkan::Headers)

