cmake_minimum_required(VERSION 3.15..4.3)

project(Calcubrute LANGUAGES C CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/lib")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/lib")

set(CCB_DIR "${CMAKE_SOURCE_DIR}")

add_compile_options($<$<CONFIG:Debug>:-O0>)
add_compile_options($<$<CONFIG:Debug>:-g>)

include(FetchContent)

set(VOLK_HEADERS_ONLY ON)

# Download Vulkan-Headers and Volk from Github
FetchContent_Declare(VulkanHeaders
    GIT_REPOSITORY https://github.com/KhronosGroup/Vulkan-Headers.git
    GIT_TAG        main
    GIT_SHALLOW    TRUE
)
FetchContent_Declare(volk
    GIT_REPOSITORY https://github.com/zeux/volk.git
    GIT_TAG        master
    GIT_SHALLOW    TRUE
)

set(VULKAN_HEADERS_ENABLE_MODULE OFF)
set(VOLK_HEADERS_ONLY ON)
set(VOLK_INSTALL OFF)

# Use fetched Vulkan::Headers target even when a system SDK is present
set(VOLK_PULL_IN_VULKAN OFF)

FetchContent_MakeAvailable(VulkanHeaders volk)

set(CONFIG_HEADER "${CCB_DIR}/include/calcubrute/__device.h")

add_subdirectory(config)
add_subdirectory(src)

