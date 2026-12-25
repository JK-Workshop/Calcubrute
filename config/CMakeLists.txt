add_executable(config
    "${CMAKE_CURRENT_SOURCE_DIR}/features.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/properties.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/main.c"
)

target_compile_definitions(config PRIVATE
    VK_NO_PROTOTYPES
)

target_link_libraries(config PRIVATE
    volk::volk_headers
    Vulkan::Headers
)

