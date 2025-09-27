cmake_minimum_required(VERSION 3.26)

project(MMOCore VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(MMOCore_BUILD_TESTS "Build MMOCore test suite" ON)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(Dependencies)
mmocore_configure_vulkan()
mmocore_configure_sdl()
mmocore_configure_asio()

add_subdirectory(src)

if(MMOCore_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
