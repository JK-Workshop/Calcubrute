add_library(calcubrute STATIC
    "${CMAKE_CURRENT_SOURCE_DIR}/context.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/memory.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/program.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/tensor.c"
)

add_dependencies(calcubrute config_header)

target_include_directories(calcubrute PRIVATE
    "${CCB_DIR}/include"
)

target_compile_definitions(calcubrute PRIVATE
    VK_NO_PROTOTYPES
)

target_link_libraries(calcubrute PRIVATE
    volk::volk_headers
    Vulkan::Headers
)

