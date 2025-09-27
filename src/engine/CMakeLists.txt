set(mmocore_engine_sources
    core/application.cpp
    core/application_config.cpp
    core/clock.cpp
    core/logger.cpp
    core/tick_rate_controller.cpp
    client/client_application.cpp
    client/subsystem_manager.cpp
    client/window_subsystem.cpp
    rendering/null_renderer.cpp
    input/null_input_backend.cpp
    audio/null_audio_backend.cpp
    server/server_application.cpp
    server/network/message.cpp
    server/network/network_manager.cpp
    server/network/protocol.cpp
    server/network/transport.cpp
    window/null_window_backend.cpp
)

set(mmocore_engine_optional_sources)

if(MMOCORE_HAS_VULKAN)
    list(APPEND mmocore_engine_optional_sources rendering/vulkan_renderer.cpp)
endif()

if(MMOCORE_HAS_SDL)
    list(APPEND mmocore_engine_optional_sources window/sdl_window_backend.cpp)
endif()

if(MMOCORE_HAS_ASIO)
    list(APPEND mmocore_engine_optional_sources server/network/async_tcp_transport.cpp)
endif()

add_library(mmocore_engine STATIC
    ${mmocore_engine_sources}
    ${mmocore_engine_optional_sources}
)

target_include_directories(mmocore_engine
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

target_compile_features(mmocore_engine PUBLIC cxx_std_23)

if(MSVC)
    target_compile_options(mmocore_engine PRIVATE /W4 /permissive- /EHsc)
else()
    target_compile_options(mmocore_engine PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(MMOCORE_HAS_VULKAN)
    target_compile_definitions(mmocore_engine PUBLIC MMOCORE_ENABLE_VULKAN)
    target_link_libraries(mmocore_engine PUBLIC Vulkan::Vulkan)
endif()

if(MMOCORE_HAS_SDL)
    target_compile_definitions(mmocore_engine PUBLIC MMOCORE_ENABLE_SDL)
    target_link_libraries(mmocore_engine PUBLIC SDL2::SDL2)
endif()

if(MMOCORE_HAS_ASIO)
    target_compile_definitions(mmocore_engine PUBLIC MMOCORE_ENABLE_ASIO ASIO_STANDALONE)
    target_link_libraries(mmocore_engine PUBLIC asio::asio)
    if(WIN32)
        target_link_libraries(mmocore_engine PUBLIC ws2_32)
    endif()
endif()

add_library(mmocore::engine ALIAS mmocore_engine)
